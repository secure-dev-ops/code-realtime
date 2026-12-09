The sections below summarize experiences and best practises from completed migration projects.

## Art Exporter Warnings
It's typical to get a big number of warnings the first time you run the Art Exporter on a model. Each warning has an id that starts with 1, for example `WARNING[1002]`. Even if it's likely that the majority of these warnings are harmless and can be ignored, it's very much recommended that you read and understand each warning. Go through all warnings with a certain id. Once you have done that, and determined that those warnings are safe to ignore, you can disable them in the {$rtist.name$} preferences at **RealTime Development - Build/Transformation - C++ - Rule Configuration**. For example, to disable all warnings with id 1002 add the rule configuration `X1002`.

For some warnings you may instead choose to update the {$rtist.name$} model to get rid of them.

When a warning has been analyzed and you have either disabled it, or updated the model to get rid of it, then run the Art Exporter again to get a new (shorter) list of warnings. Then do the same for the next warning id and repeat until the Art Exporter does not report any warnings for your model.

## Post Migration Script
When you decide to make a change in the model to be migrated (for example to address an Art Exporter [warning](#art-exporter-warnings), or add a [missing include directive](#missing-include-directives)) it's of course best if the change can be made in a way that doesn't break the build of the model in {$rtist.name$}. However, sometimes this may not be possible due to differences between how {$product.name$} and {$rtist.name$} work. An alternative to making a breaking change in the {$rtist.name$} model can be to instead update the migrated {$product.name$} files.

You can write a script (e.g. a Bash script) which can make such updates after the Art Exporter has run. Such a post migration script acts like a customization of the Art Exporter, and can also be useful for working around bugs or limitations. By applying the changes with a script rather than doing them manually, you can easily repeat the migration multiple times, something that is often needed during a migration project that can last several weeks for big models.

![](images/post-migration-script.png)

In general there are two categories of migration problems which a post migration script may need to handle:

1) Differences in how {$product.name$} and {$rtist.name$} work, typically differences in how the code is generated.
   
2) Limitations (or bugs) in the Art Exporter.

The sections below cover all known scenarios which currently must be handled by a post migration script.


### Updating Names in Code Snippets
As explained in [Capsule Class Name](#capsule-class-name) there is a difference between {$rtist.name$} and {$product.name$} in how capsule classes and capsule type descriptors are named. The Art Exporter tries to automatically update such references in code snippets. When it's able to detect and update such a name it will print a [warning](#art-exporter-warnings). It's strongly recommended that you review these warnings to confirm that the update is correct.

In some cases, however, the Art Exporter will fail to detect these names, and therefore not update them. This can for example happen if they are enclosed in conditional compilation blocks. If you get compilation errors caused by names that were not updated correctly, it's recommended to update them using a [post migration script](#post-migration-script) that can accurately detect and update the name.

### Removal of Unnecessary Casts
There is a difference in how {$product.name$} and {$rtist.name$} generate code for transitions of a state machine. The so called chain functions (corresponding to non-triggered transitions) are in {$product.name$} generated to virtual member functions, while in {$rtist.name$} they become non-virtual member functions. The reason for this difference is to avoid code duplication. In {$rtist.name$} a single transition code snippet will sometimes be generated into multiple C++ files, but this does not happen in {$product.name$}. The virtual chain functions make it possible to override them, if a non-triggered transition is redefined, or to call an inherited chain function, if a non-triggered transition is inherited.

In {$rtist.name$} the type of the `rtdata` parameter for a chain function is sometimes set to `const void*` even if the event that triggers it has a specific data type. This for example happens when an inherited non-triggered transition, defined in a base capsule, is part of a compound transition that starts with a triggered transition defined in a derived capsule. Code for such transitions in {$rtist.name$} therefore had to use casts to convert `rtdata` to a typed value. For example:

``` cpp
float f = *static_cast<float*>(const_cast<void*>(rtdata));
```

Such casts are unnecessary, and may cause compilation errors, in {$product.name$}, where `rtdata` already is typed by the event data type. A post migration script should remove such casts.

### Missing Forward Declarations of Type Descriptors
In {$rtist.name$} all types are present in generated files, and their type descriptors are present in the same files. However, in {$product.name$} many types are instead regular C++ source files, and only their type descriptors are present in generated files. Because of this difference it's sometimes necessary to forward declare type descriptors if they are used from another source file, since generated files cannot be included from source files.

Note that type descriptors for nested types in {$rtist.name$} also become nested, while in {$product.name$} they get a "flattened" name instead. For example, a type descriptor for a nested type `A::B` becomes `A::RTType_B` in {$rtist.name$}, but `RTType_A_B` in {$product.name$}. Forward declarations for the type descriptors must be generated accordingly.

### Conditional Compilation Macros Used in Code Snippets
The Art Exporter updates the "Implementation Preface" code snippet for a capsule with include directives of type descriptor files, corresponding to the "implementation" dependencies defined for the capsule in {$rtist.name$}. They are placed at the very beginning of that code snippet, before any user-defined code. However, if that user defined code is a conditional compilation macro, used for only compiling the capsule code on a certain platform, then the code inserted by the Art Exporter will anyway be compiled on all platforms. In this case, a post migration script has to move the include directives so they come after the conditional compilation macro instead.

``` cpp
// Art Exporter places include directives here...
#if (defined (TARGET_LINUX))
// ...but they should be placed here, to avoid that they cause problems when compiling for other platforms
#endif
```

### Combined Use of Local and Inherited Trigger Guards
In {$rtist.name$} it's possible to add a local trigger guard for the trigger of a transition that is inherited and has a trigger guard in the base capsule too. The meaning of this is that both the local and the inherited trigger guard must evaluate to `true` for the trigger to be enabled so the transition can be triggered. In {$product.name$}, however, transition triggers are always locally defined. If a transition trigger is inherited the Art Exporter generates a local trigger guard that uses the `CALLSUPER` macro for invoking the inherited trigger guard function. If the Art Exporter detects that there is both a local and an inherited trigger guard, or multiple inherited trigger guards, it will print a warning and **only** invoke one of the trigger guards (the local one, or the one defined in the closest base capsule). A post migration script needs to update such guards to include also the other trigger guards. In many cases this can be done by simply returning the expression `B && L` where `B` is the inherited trigger guard and `L` is the local trigger guard. 

Note that at every level in the capsule inheritance hierarchy {$rtist.name$} allows to add a local trigger guard. This means that for the general case the trigger guard expression becomes `B1 && B2 && ... && Bn && L` where `B1` is the trigger guard for the most general base capsule, `Bn` is the trigger guard for the direct base capsule and `L` is the local trigger guard.


## Capsule Class Name
In {$rtist.name$} the C++ class that is generated from a capsule has the suffix `_Actor` appended to its name. {$product.name$} does not add this suffix in order to make code snippets more readable. To avoid a name clash with the type descriptor for the capsule (which in {$rtist.name$} has the same name as the capsule), {$product.name$} adds the prefix `RTType_` to its name. This is consistent with the prefix used for all other type descriptors.

The Art Exporter scans code snippets and tries to automatically update references to a capsule class (remove `_Actor`) or its type descriptor (prepend `RTType_`). For each replacement made it will print a warning. For example:

```
WARNING[1012] : file:<URI> : Updated a supposed capsule class reference from "SomeCapsule" to "RTType_SomeCapsule" in code snippet "Guard".
```

It's recommended to manually confirm that the replacement that was done is correct. Once you have confirmed that each automatic replacement is correct you can turn off the warning 1012 as explained in [Art Exporter Warnings](#art-exporter-warnings).

## Missing Include Directives
In {$rtist.name$} all generated files include the main TargetRTS header file `RTStructures.h`. No analysis is done to determine if this include is actually necessary or not. In {$product.name$} this include is only added for files that have a dependency on the TargetRTS. This makes compilation of C++ files that do not depend on the TargetRTS faster.

The Art Exporter has an option `Include TargetRTS headers in all exported C++ files`. If it is set an include of `RTStructures.h` will be added to all exported files, just like {$rtist.name$} works. You may use this option as a quick way to resolve compilation errors caused by this missing include directive, but the recommended long term solution is to update the model to add the include directive only where it's required.

There may also be other include files that are missing in your model, but where the code generated by {$rtist.name$} still compiles (because the required include file gets indirectly included through another include file). Also here the recommended solution is to update the model to add the missing include. Follow the general best practise in C++ which is:

1) If a file doesn't use anything from an included file, then remove the #include directive completely. Unnecessary include directives makes compilation slower and can lead to unwanted circular dependencies.

2) If a file uses only pointers or references to a type, then forward declare the type. Do not include the file where the type is defined.

3) For all other references to declarations, include the file that contains the declaration. Do not rely on that the file gets indirectly included through another included file.

## Variables in TC Properties
{$rtist.name$} supports various [variables](https://model-realtime.hcldoc.com/help/topic/com.ibm.xtools.rsarte.webdoc/Articles/Building/Building%20CPP%20Applications/Applying%20Transformation%20Configurations/Dynamic%20Properties.html?cp=23_2_0_1_0_2) in TC properties. Some variables are predefined while others can be defined by the user in Eclipse preferences. Only a few of these variables can be automatically expanded by the Art Exporter.

If you have a variable in the exported TC that is not defined in {$product.name$} you can define an environment variable, either globally or in the shell from where you launch {$product.name$}. Some [TC variables](../building/transformation-configurations.md#transformation-configuration-variables) are expanded by {$product.name$}, while others are copied into the generated make file and will be expanded by the make tool. Note that some make tools (e.g. nmake) require environment variable names to be in all uppercase. For example, if you have used the predefined variable `${workspace_loc}` in inclusion paths or paths to object files, you may need to convert it to uppercase `${WORKSPACE_LOC}` in order for it to be expanded to the value of an environment variable with this name.

## Top Make Command
{$rtist.name$} TCs have two properties `Top make command` and `Top make arguments` which are typically used for performing "pre-make" commands before the real build of the TC starts. For example, the top make command can invoke a script, copy files needed during the build etc.

{$product.name$} TCs don't have these properties. Instead you can create a [build task](../building/build-tasks.md) which can perform these commands. You can then either invoke this build task manually before building the TC, or create a combined build task which both performs the "pre-make" commands and then invokes the Art Compiler to build the TC.

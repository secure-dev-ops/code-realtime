A transformation configuration (or TC for short) contains all properties needed for transforming Art files into C++ code and for building the generated code into an application or a library. It is a text file in JavaScript format with the file extension .tcjs. Using JavaScript for defining build properties has many advantages. For example, it allows for [dynamic properties](build-variants.md#dynamic-transformation-configurations) where the value is not a static value but computed dynamically by JavaScript code when the TC is built.

{$product.name$} provides a dedicated language server for TCs to make them just as easy to work with as Art files. A [form-based editor](#form-based-tc-editor) is also provided as an alternative.

## Creating Transformation Configurations
To create a new TC select a file in the workspace folder that contains the Art files you want to transform to C++. Then invoke the command **File - New File - New Transformation Configuration**. In the popup that appears specify the name of the TC or keep the suggested default name.

![](images/default-tc-name.png)

A .tcjs file will be created with the minimal contents. Specify the mandatory [topCapsule](#topcapsule) property (if you are building an executable) and any other [properties](#properties) needed.

## Setting a Transformation Configuration as Active
You can have more than one TC in your workspace, and also multiple TCs in the same workspace folder, but at most one TC in each workspace folder can be **active**. {$product.name$} uses the active TC for the following:

* It controls how to automatically generate C++ code from the Art files in the workspace folder. In this respect it corresponds directly to the [`--tc`](art-compiler.md#tc) option for the [Art Compiler](art-compiler.md).
* It affects how references in Art files are bound to Art elements in other Art files. More precisely, the [sources](#sources) and [prerequisites](#prerequisites) properties of the active TC define the global scope, that is which Art elements that are  globally visible. All such global scope elements must have unique names (see [TC_7019](../validation.md#tc_7019_duplicatenamesinglobalscope) for more information).

!!! note 
    If you don't set a TC as active none of the above will work (or will work incorrectly). It's therefore strongly recommended to create a TC and set it as active as early as possible when you start to work in a new Art workspace folder.

Set a TC as active by right-clicking on it and perform the command **Set as Active**. An active TC is marked with a checkmark.

![](images/active-tc.png)

If the active TC has [prerequisites](#transformation-configuration-prerequisites), those too will be set as active. This ensures that the results you get when working with Art files in the IDE will be the same as when you will build the TC using the [Art Compiler](art-compiler.md). 

You can deactivate an individual TC by removing the file `art_build_settings.json` in the `.vscode` folder. To deactivate all TCs in the workspace use the **Deactivate All** command in the [Art Build view](#art-build-view).

## Editing Transformation Configurations
You can edit a TC directly as a JavaScript file in the text editor. Features such as content assist, navigation and hover tooltips work very similar to how they work for an Art file:

* Use content assist (++ctrl+space++) after typing `tc.` to get the list of all available TC properties that can be set. You can also use content assist in many places to get suggestions for valid TC property values, for example the list of available top capsules.

![](images/tc-editor-content-assist.png)

* Certain references in the TC can be navigated by ++ctrl++ + click. For example, you can navigate to the top capsule.
  
![](images/tc-editor-navigation.png)

* Rest the cursor on a TC property name to get more information about the property.

![](images/tc-editor-tooltip.png)

* TC properties are validated when edited and found problems will be reported. Click the "More information" hyperlink for a more detailed description of a problem, including suggestions for how to fix it.

![](images/tc-editor-validation.png)

### Form-based TC Editor
As an alternative to editing a TC as a JavaScript file {$product.name$} also provides a form-based editor which may be easier to use, especially until you are familiar with all TC properties that exist and what they mean.

To open the form-based TC editor, right-click on a TC file and invoke the context menu command **Edit Properties (UI)**. 

![](images/tc-editor.png)

The editor groups the TC properties into four sections:

* **General**: Properties which define the scope of the TC (which elements to transform to C++ and where to place generated files)

* **Code Generation**: Properties that control how Art elements are transformed into C++ code, and other properties that affect the generated code

* **Build**: Properties that control how generated C++ code is built into a library or an executable

* **Threads**: Properties related to [threads](#threads) used by the application

Each available TC property has its own widget for viewing and editing the value. The type of widget depends on the type of TC property. For example, an enumerated property like "C++ Code Standard" uses a drop down menu.

![](images/tc-editor-cpp-code-standard.png)

Click the info button to view documentation about a certain TC property. Click the button again to hide the documentation.

![](images/tc-editor-info-button.png)

Certain TC properties have default values. Such values are not stored in the TC file, but the TC editor still shows them so you can know what value will actually be used unless you set a custom value for such a property.

![](images/tc-editor-default-value.png)

You can tell which TC properties that have a custom (i.e. non-default) value set by looking at the color of the property name. Properties with custom values set have names shown in blue which are hyperlinks that will navigate to the value in the TC file. Such properties also have a "Delete" button which can be used for deleting the property value (i.e. to restore the property to use its default value).

![](images/tc-with-value.png)

You can freely choose if you want to edit TC files as text files or using the form-based TC editor, and you can even use both at the same time. The form-based TC editor is automatically updated as soon as you edit the TC file, and the TC file is automatically updated when a widget with a modified value loses focus. 

### Custom TC Properties
You can add your own custom properties to a TC by simply assigning a value to them. This allows you to persist your own custom data in TC files. Here is an example:

``` js
tc.customBuild = true;
```

Custom properties are ignored when building the TC, but can be seen and used by [Build Variant scripts](build-variants.md) when implementing a custom way of building your application.

In the TC text editor custom properties can be recognized by a tooltip that says "any":

![](images/custom_property.png)

In the form-based TC editor custom properties are not shown, but a hyperlink **More Properties** appears under the title text if the TC has one or many custom properties. You can click this link to navigate to the custom properties in the TC text editor.

![](images/more_properties.png)

!!! note
    The **More Properties** hyperlink is also useful for navigating to TC properties which the form-based TC editor doesn't (yet) support.

## Transformation Configuration Variables
A TC can be more dynamic, and useful in different contexts, if it uses variables instead of hard-coded values. Variables are either expanded by the code or make file generator, or by the make tool. All variables have the syntax `${VAR}` where `VAR` is the name of a variable.

!!! note
    TC properties may also refer to make file variables defined in the TargetRTS [libset](../target-rts/index.md#libset) folder. These variables have the syntax `$(VAR)`, for example `$(DEBUG_TAG)`.

### Environment Variables
A variable `${ENV}`, where `ENV` is an environment variable, can be used to substitute arbitrary strings in a TC. You can use environment variables in many TC properties, for example [inclusionPaths](#inclusionpaths) or [targetRTSLocation](#targetrtslocation). When possible, the environment variable is expanded by the make tool. This happens for [inclusionPaths](#inclusionpaths) and other properties whose values appear inside the generated make file. However, some properties, such as [targetRTSLocation](#targetrtslocation), are instead expanded by the make file generator, and others are expanded by the code generator.

You can use environment variables in JavaScript constants or variables and manipulate them as strings. They will not be expanded until they are actually used as the value of a TC property that supports environment variables. For example:

```json
const targetRTSLoc = '${TARGET_BASE}/targetRTS';
tc.customVar = targetRTSLoc; // Does not expand here; customVar == '${TARGET_BASE}/targetRTS'
tc.targetRTSLocation = targetRTSLoc; // Expands here to an absolute path when read by the make file generator
```

Environment variables that are expanded by the make tool must follow the rules for how the make tool supports this. For example, some make tools (e.g. nmake) require environment variable names to be in all uppercase. If you use such a make tool and have set an environment variable `workspace_loc`, you therefore need to refer to it in uppercase `${WORKSPACE_LOC}` in the TC.

### Workspace Related Variables
When you have opened a workspace file (`.code-workspace`) in {$product.name$} it's possible to use a few variables in a TC for constructing workspace-relative paths:

* `${workspaceFileDir}` This variable expands to the full path of the directory where the workspace file is located. It can be used in TC properties where the value is a path or a list of paths, for example [inclusionPaths](#inclusionpaths), [targetFolder](#targetfolder), [compileArguments](#compilearguments) or [linkArguments](#linkarguments).

```json
tc.inclusionPaths = ['${workspaceFileDir}/include'];
```

* `${workspaceFolder:WF}` where `WF` is the name of a workspace folder. This is a standard [Visual Studio Code variable](https://code.visualstudio.com/docs/reference/variables-reference) which expands to the full path of a workspace folder. It can currently only be used in the [prerequisites](#prerequisites) TC property to specify the location of a TC file in another workspace folder. It's possible to abbreviate this property as `${ws}`.

If you build a TC from the command-line with the Art Compiler you must specify the [`--ws`](art-compiler.md#ws) option if the TC uses any workspace related variables.

## Transformation Configuration Prerequisites
A TC can either build a library or an executable. This is controlled by the [topCapsule](#topcapsule) property. If this property is set the TC will build an executable, otherwise it will build a library. To ensure that a library gets built before an executable that links with it, you can set the [prerequisites](#prerequisites) property of the executable TC to reference the library TC. Doing so will also cause the executable to link with the library automatically (i.e. you then don't need to manually set-up necessary preprocessor include paths or linker paths using other TC properties).

If you change the prerequisites of a TC you should again [set it as active](#setting-a-transformation-configuration-as-active) so that the prerequisite TCs also become active.

When you clean a TC with prerequisites, the prerequisites are cleaned too. This ensures that when you later build the TC again, it will be a fully "clean build" where everything gets rebuilt again.

### Accessing the Top TC from a Prerequisite TC
A library TC that is built as a prerequisite of an executable TC should typically use the same values for many TC properties as are used by the executable TC. For example, both TCs should be compiled with the same compiler and use the same [TargetRTS configuration](../target-rts/index.md#target-configurations), otherwise build inconsistencies could occur. To avoid the need of duplicating such common properties both in the executable TC and in all its prerequisite library TCs, it's possible to access properties of the executable TC in the library TC. Here is an example:

``` js
tc.compileArguments = TCF.getTopTC().eval.compileArguments;
```

The function [`TCF.getTopTC()`](build-variants.md#gettoptc) will at build-time return a reference to the TC that is at the "top" of the prerequisite hierarchy, i.e. the TC on which the build command is performed. It's typically an executable TC, but could also be a library TC (in case you build a library that depends on other libraries).

Note that when a TC property value is constructed based on the value of another TC property (here coming from the top TC) the [`eval`](#eval) property should be used to ensure all default values get expanded into real values.

### Precompiled Library
A precompiled library is like any other library TC, but with two differences:

1) It is not built when an executable that has it as a prerequisite is built

2) It is not cleaned when an executable that has it as a prerequisite is cleaned

A precompiled library has the TC property [precompiledLibrary](#precompiledlibrary) property set to specify a library file. When building a TC that has the precompiled library as a prerequisite it will directly link with that library, without first building it. 

Using a precompiled library can be useful for libraries that are used frequently but that are changed infrequently. The overall idea is that since the library is so rarely modified, it's enough that one person in the team builds it, and then makes the built library file available in a shared location for other people in the team to use. When the library do need to change, the precompiled library TC can be built as usual, for example by means of the **Build** context menu command. The resulting library is placed in the location specified by the [precompiledLibrary](#precompiledlibrary) property.

## Art Build View
{$product.name$} provides a view called **Art Build** which makes several workflows related to TCs easier. The view shows all TCs that are present in the workspace so you don't have to find them in the Explorer view under each workspace folder. For each TC its prerequisites are shown below in a tree structure. This allows to quickly see which TCs a certain TC depends on through its prerequisites without having to open the TC editor.

![](images/art-build-view.png)

The smaller gray text to the right of the TC name tells in which workspace folder the TC is located. This helps since it's common to have TCs with the same name in a workspace.

You can edit a TC by double-clicking on it. This will open the TC in a text editor.

When a TC is selected in the Art Build view you can use the toolbar buttons for building, cleaning and running it. 

!!! tip
    It's common to build the same TC many times when developing an Art application. By keeping that TC selected in the Art Build view you can quickly build it by just pressing its Build toolbar button. Building the TC from the Explorer view requires you to first find it which can be cumbersome since the Explorer view selection changes frequently.

There are also a few useful commands in the Art Build view toolbar:

![](images/art-build-view-toolbar.png)

* **Refresh** In most cases the Art Build view refreshes automatically when TCs are modified. However, if needed you can force a refresh by pressing this button.

* **Clean All** Cleans all TCs by removing all target folders in the workspace. Everything contained in the target folder will be deleted (generated code, makefiles, built binaries, etc). A message will be printed in the Art Server output channel in case all target folders could be successfully removed, or if not, which ones that could not be deleted.

* **Synchronize All Code Snippets** Propagates changes in code snippets of generated files made outside of {$product.name$}. See [Synchronizing External Edits](index.md#synchronizing-external-edits).

* **Collapse All** Collapses all TCs to not show any prerequisites.

* **Deactivate All** Makes all TCs non-active. This makes it easier to switch from building one set of active TCs to another.

## Properties
Below is a table that lists all properties that can be used in a TC (in addition to [custom properties](#custom-tc-properties)). Note that many TC properties have default values and you only need to specify a value for a TC property if its different from the default value. Each property is described in a section of its own below the table.

<p id="tc_properties"/>

| Property | Type | Default Value | 
|----------|:-------------|:-------------|
| [capsuleFactory](#capsulefactory) | String | N/A
| [commonPreface](#commonpreface) | String | N/A
| [compileArguments](#compilearguments) | String | N/A 
| [compileCommand](#compilecommand) | String | `"$(CC)"`
| [copyrightText](#copyrighttext) | String | N/A 
| [cppCodeStandard](#cppcodestandard) | Enum string | N/A (Compiler Default)
| [eval](#eval) | TC object | N/A
| [executableName](#executablename) | String | `"$(TOP_CAPSULE)$(EXEC_EXT)"`
| [guardExpressions](#guardexpressions) | Boolean | `true`
| [inclusionPaths](#inclusionpaths) | List of strings | `[]`
| [libraryName](#libraryname) | String | `"$(LIB_PFX)$(TCONFIG_NAME)$(LIB_EXT)"`
| [linkArguments](#linkarguments) | String | N/A
| [linkCommand](#linkcommand) | String | `"$(LINK)"`
| [makeArguments](#makearguments) | String | N/A
| [makeCommand](#makecommand) | String | `"$defaultMakeCommand"`
| [precompiledLibrary](#precompiledlibrary) | String | N/A
| [prerequisites](#prerequisites) | List of strings | `[]`
| [sources](#sources) | List of strings | `["**/*.art", "**/*.h", "**/*.cpp"]`
| [sourceSubdirectory](#sourcesubdirectory) | String | N/A
| [targetConfiguration](#targetconfiguration) | String | Depends on current operating system
| [targetConfigurationName](#targetconfigurationname) | String | `"default"`
| [targetFolder](#targetfolder) | String | Name of TC with `"_target"` appended
| [targetRTSLocation](#targetrtslocation) | String | `"${code_rt_home}/TargetRTS"`
| [threads](#threads) | List of Thread objects | List of two Thread objects (MainThread and TimerThread)
| [topCapsule](#topcapsule) | String | N/A
| [unitName](#unitname) | String | `"UnitName"`
| [unitSubdirectory](#unitsubdirectory) | String | N/A
| [userLibraries](#userlibraries) | List of strings | `[]`
| [userObjectFiles](#userobjectfiles) | List of strings | `[]`

### capsuleFactory
This property can be used for specifying a global capsule factory that can control how all capsule instances in the application are created and destroyed. One scenario where this is useful is when implementing dependency injection for capsule creation. See [Capsule Factory](../target-rts/capsule-factory.md) and [Dependency Injection](../target-rts/dependency-injection.md) for more information.

The value of this property should be a C++ expression of type [`RTActorFactoryInterface*`](../targetrts-api/class_r_t_actor_factory_interface.html). If the expression contains the variable `$(CAPSULE_CLASS)` it will be replaced with the name of the C++ class for the capsule. This can be useful for implementing a generic capsule factory which takes the capsule class as a template parameter.

``` js
tc.capsuleFactory = '&CapsuleFactory::factory';
```

Note that you can override the use of the global capsule factory by providing a [local capsule](../art-lang/index.md#part-with-capsule-factory) factory for a specific part.

### commonPreface
This property allows you to write some code that will be inserted verbatimly into the header unit file (by default called `UnitName.h`). Since the header unit file is included by all files that are generated from the TC, you can use the common preface to define or include definitions that should be available everywhere in generated code.

``` js
tc.commonPreface = `
#include <iostream>
`;
```

Note that if you specify some common preface code for a library TCs, then all code that gets generated from TCs which have that library TC as a prerequisite will include that code. This makes it easy to create a library which provides an API in the form of one or many header files. Just write include directives for all those header files in the `commonPreface` property of the library TC. An executable TC that has the library TC as a prerequisite can then directly use the API provided by the library header files.

### compileArguments
Specifies the arguments for the C++ compiler used for compiling generated C++ code. Note that some compiler arguments may already be specified in the TargetRTS configuration that is used, and the value of this property will be appended to those standard compiler arguments. 

``` js
tc.compileArguments = '$(DEBUG_TAG)'; // Compile code for debugging
```

### compileCommand
Specifies which C++ compiler to use for compiling generated C++ code. The default value for this property is `$(CC)` which is a variable that gets its value from the TargetRTS configuration that is used.

### copyrightText
This property may be used to insert a common comment block in the beginning of each generated file, typically a copyright text. 

``` js
tc.copyrightText = 
`
Copyright © 2024 
All rights reserved!
`;
```

You can use a multi-line text with empty lines in the beginning and end as shown above, to make the TC more readable. Such empty lines will be ignored by the code generator.

### cppCodeStandard
Defines the C++ language standard to which generated C++ code will conform. Valid values for this property are `C++ 98`, `C++ 11`, `C++ 14`, `C++ 17`, `C++ 20` and `C++ 23`. If you need to compile generated code with a very old compiler that doesn't even support C++ 98 you can set this preference to `Older than C++ 98`.

It's recommended to set this property to be explicit about what C++ code standard to use. Doing so ensures that the code generator generates C++ that complies with the selected code standard, and that the C++ compiler also will compile it with the same code standard. The C++ language server will also use the same code standard to ensure a correct behavior when working with the generated C++ code in the UI.

If you don't set the [cppCodeStandard](#cppcodestandard) property, generated code will comply with C++ 17. But in that case no code standard flag will be passed to the compiler, and instead the compiler's default code standard will be used. Refer to the documentation of your compiler to know which code standard it uses by default. The same is true for the language server; it will use a default code standard.

Note that even if the TargetRTS can be compiled also with old C++ compilers, some features will not be available for code standards older than C++ 11. 

### eval
This is a special property that returns a copy of the TC where all properties with implicit default values have been expanded into real values. It's useful when you want to define a TC property value based on the value of another TC property which has a default value.

As an example consider this TC file which builds an application where the copyright statement is placed in the unit header file:

``` js
let tc = TCF.define(TCF.ART_TO_CPP);
tc.commonPreface = `
/** Copyright by me */
`;
tc.copyrightText = "See copyright in " + tc.eval.unitName + ".h";
```

This TC doesn't set the value of the [unitName](#unitname) property, but it has a default value ("UnitName") which can be obtained by means of the `eval` property. If you would directly access `tc.unitName` in the above example, the string "undefined" would be returned when the [unitName](#unitname) property has not been explicitly set.

The `eval` property is often used together with the `TCF.getTopTC()` function as described [here](#accessing-the-top-tc-from-a-prerequisite-tc).

### executableName
Specifies the name of the executable that is built by the TC. This property is only applicable for TCs that build executables.

The default value of this property is "`$(TOP_CAPSULE)$(EXEC_EXT)`" where `$(TOP_CAPSULE)` is the name of the [`topCapsule`](#topcapsule) and `$(EXEC_EXT)` is a variable for the file extension which gets its value from the TargetRTS configuration that is used.

### guardExpressions
By default {$product.name$} allows a guard code snippet to be specified either as a boolean expression, or as a return statement that returns a boolean expression. This relies on that the code generator can syntactically conclude if a guard code is an expression or a statement. In some situations this may not be possible, for example if guard code uses macros, and then there may be errors in the generated code. If you encounter this you can set this property to `false`. The code generator will then treat all guard code snippets as return statements.

### inclusionPaths
Specifies additional include paths for the C++ preprocessor in addition to "standard" ones such as the location of TargetRTS include files. If your application links with a [user library](#userlibraries) or [user object file](#userobjectfiles) you need to add the location of the header file(s) that belong to the library or object file.

``` js
tc.inclusionPaths = ["/libs/myLib1/includes", "/libs/myLib2/includes"];
```

Note that you don't need to add inclusion paths for target folders of prerequisite TCs. They are added automatically by the make file generator. You also don't need to explicitly add the workspace folder, or any of its subfolders, that contain C++ header files that your application uses. Such folders are also automatically added by the make file generator (see [this chapter](build-cpp-files.md)).

Inclusion paths may contain [environment variables](#environment-variables), to be expanded by the make tool. Note that some make tools (e.g. nmake) convert such environment variables to upper case.

``` js
tc.inclusionPaths = ["${WORKSPACE_LOC}/includes"];
```

### libraryName
Specifies the name of the library that is built by the TC. This property is only applicable for TCs that build libraries.

The default value of this property is "`$(LIB_PFX)$(TCONFIG_NAME)$(LIB_EXT)`" where `$(LIB_PFX)` is a prefix and `$(LIB_EXT)` is a file extension which get their values from the TargetRTS configuration that is used. `$(TCONFIG_NAME)` expands to the name of the TC file (only the base name, not including the file extension).

### linkArguments
Specifies the arguments for the C++ linker used for linking object files and libraries into an executable. This property is only applicable for TCs that build executables.

``` js
tc.linkArguments = '/DEBUG'; // Build executable for debugging with Visual Studio
```

### linkCommand
Specifies which C++ linker to use for linking object files and libraries into an executable. The default value for this property is `$(LINK)` which is a variable that gets its value from the TargetRTS configuration that is used. This property is only applicable for TCs that build executables.

### makeArguments
Specifies the arguments for the [make command](#makecommand) to be used.

``` js
tc.makeArguments = '-s'; // Silent make (do not print build commands to the terminal)
```

### makeCommand
Specifies which make command to use for processing the generated make file. By default the make command is `$defaultMakeCommand` which gets its value from which TargetRTS configuration that is used.

### precompiledLibrary
This property can be set to the location of a library file that has been precompiled. A TC which has this property set is a [precompiled library TC](#precompiled-library), and will not be built or cleaned when a TC that has it as a prequisite is built or cleaned. The path to the library file can either be absolute, or relative to the location of the TC file that has the property set. It's possible to use [environment variables](#environment-variables) in the path. Such environment variables are expanded by the make tool.

``` js
tc.precompiledLibrary = "${LIB_LOCATION}/mylib.a";
```

Note that the library file specified by this property must exist when building a TC that has the precompiled library TC as its prerequisite; otherwise an error will be reported by the linker.

### prerequisites
This property is a list of references to other TCs that need to be built before the current TC. It's typically used to express that a library TC is a prerequisite of an executable TC, which means the library TC needs to be built before the executable TC. Below is an example where an executable TC has a library TC as a prerequisite:

``` js
tc.prerequisites = ["../MyLibrary/lib.tcjs"]; 
```

Prerequisite TCs can either be specified using absolute or relative paths. Relative paths are resolved against the location of the TC that has the property set.

You can also use the [variable](#workspace-related-variables) `${workspaceFolder}` in prerequisite paths. This is often useful as it makes it possible to reference a prerequisite TC based on another workspace folder, regardless of where in the file system it's located. For example:

``` js
tc.prerequisites = ["${workspaceFolder:MyLibrary}/lib.tcjs"]; 
```

Note that use of [workspace-relative paths](#workspace-related-variables) requires setting the [-ws](art-compiler.md#ws) option for the Art Compiler.

For more information about this property see [Transformation Configuration Prerequisites](#transformation-configuration-prerequisites).

### sources
By default all Art files that are located in the same folder as the TC will be transformed to C++. Sometimes you may want to exclude some Art files, for example because they are built with another TC, or they contain something you want to temporarily exclude from your application without having to delete the files or comment out their contents. In these cases you can set the `sources` property to specify exactly which Art files that should be built by the TC. The value of the property is a list of strings that specify glob-style patterns and anti-patterns. An Art file will be transformed if it matches at least one pattern and doesn't match any anti-pattern. Anti-patterns start with the `!` character. In both patterns and anti-patterns you can use the wildcards `*` (matches any sequence of characters) and `?` (matches a single character). The wildcard `**` can be used to apply a pattern or anti-pattern also in subfolders. Below are a few examples:

``` js
tc.sources = ["**/*.art"]; // Transform all Art files in the folder that contains the TC, and in any subfolder.
tc.sources = ["cap1.art", "sub/cap2.art"]; // Only transform two specific Art files, one located in the folder that contains the TC and another located in a subfolder
tc.sources = ["*.art", "!code_rt_gen.art"]; // Transform all Art files except one
tc.sources = ["!code_rt_gen.art"]; // Same as above (i.e. the pattern "*.art" is optional)
tc.sources = ["source??.art", "!*_gen.art"]; // Transform all Art files with names starting with "source" and followed by two arbitrary characters. Art files with a name that ends with "_gen" are excluded.
```

!!! example
    You can find a sample application that has a TC with the "sources" property set [here]({$vars.github.repo$}/tree/main/art-comp-test/tests/tc_sources).

The `sources` property can also be used to specify which regular (i.e. non-generated) C++ files that should be included in the build. Both header files (.h) and implementation files (.cpp) can be added:

* Each C++ implementation file will be included in the build, and be compiled with the same compiler flags that are used for generated C++ files.
* Each C++ header file will be made accessible during compilation by adding its container folder to the [inclusionPaths](#inclusionpaths) property.

If you don't set the `sources` property its default value is `['**/*.art', '**/*.h', '**/*.cpp]`. That is, by default all Art files and C++ implementation files will be built, and all C++ header files are automatically accessible.

For more information about including non-generated C++ source files in a build, see [this chapter](build-cpp-files.md).

### sourceSubdirectory
This property can be set to place generated source files into a sub folder within the [target folder](#targetfolder). It should be a string that is valid as the name of a folder.

``` js
tc.sourceSubdirectory = 'subdir';
```

### targetConfiguration
Specifies which [TargetRTS configuration](../target-rts/index.md#target-configurations) to use. The TargetRTS location specified in the [targetRTSLocation](#targetrtslocation) property defines valid values for this property. If this property is not specified, and the default TargetRTS location from the {$product.name$} installation is used, then it will get a default value according to the operating system that is used. For Windows a MinGw-based configuration will be used, while for Linux a GCC-based configuration will be used.

``` js
tc.targetConfiguration = "WinT.x64-VisualC++-17.0";
```

### targetConfigurationName
This property maps to a subfolder of the [target folder](#targetfolder) where all generated files that are not source code will be placed. This includes for example makefiles and the files that are produced by these makefiles (typically binaries). The default value of this property is `default`.

### targetFolder
Specifies where files generated from the TC will be placed. This property is usually just set to a name, and then a target folder with that name will be created next to the folder that contains the TC. When the build runs from the UI, that target folder is then added as a workspace folder, which will cause you to be prompted about if you trust the authors of the files in that folder. It's safe to answer yes since all files in that folder are automatically generated by {$product.name$}. 

You can specify an absolute path to a target folder if you prefer generated files to be placed in a certain location that is accessible to everyone in the team, for example a shared network drive. If you instead use a relative path it will get resolved relative to a desired output folder. For a UI build the output folder is set using the setting [`code-rt.build.outputFolder`](../settings.md#output-folder). When building with the Art Compiler the output folder is instead set using the [`--out`](art-compiler.md#out) option. If you haven't set the desired output folder, relative paths will instead be resolved against the folder that contains the workspace folder that contains the TC where the `targetFolder` property is set. 

Use forward slashes as path separator in this property. 

If this property is not specified it defaults to the name of the TC, with `_target` appended. For example, if the TC is called `app.tcjs`, the target folder will default to `app_target`.

### targetRTSLocation
Specifies the location of the TargetRTS to use. If no value is set for this property the TargetRTS from the {$product.name$} installation will be used. If you want to use another TargetRTS specify the full path to the `TargetRTS` folder (including that folder itself). Use forward slashes as path separator. For example:

``` js
tc.targetRTSLocation = "C:/git/rsarte-target-rts/rsa_rt/C++/TargetRTS";
```

### threads
Specifies the threads used by the application. If no value is set for this property the application will have two default threads:

* **MainThread**
Runs all capsule instances in the application. It's implemented in the TargetRTS by the [RTPeerController](../targetrts-api/class_r_t_peer_controller.html) class.

* **TimerThread**
Runs all timers in the application. It's implemented in the TargetRTS by the [RTTimerController](../targetrts-api/class_r_t_timer_controller.html) class.

Both these threads will have a stack size of 20kB and run at a normal priority.

If your application needs a different thread configuration, or threads with different properties, you need to set the `threads` property. Note that you cannot just specify threads in addition to the default ones mentioned above, but must always specify all threads. Here is an example where the default threads are present, plus one additional user-defined thread:

``` js
tc.threads = [
{
    name: 'MainThread',
    implClass: 'RTPeerController',
    stackSize: '20000',
    priority: 'DEFAULT_MAIN_PRIORITY'
},
{
    name: 'TimerThread',
    implClass: 'RTTimerController',
    stackSize: '20000',
    priority: 'DEFAULT_TIMER_PRIORITY'
},
{
    name: 'MyThread',
    implClass: 'RTPeerController',
    stackSize: '20000',
    priority: 'DEFAULT_MAIN_PRIORITY',
    logical: [
        'MyLogicalThread'
    ]
}
];
```

Note that for user-defined threads, like `MyThread` above, you need to specify one or many logical threads that are mapped to it. These are references to threads that your application use instead of refering directly to a physical thread. This indirection makes it possible to change how capsule instances of your application are run by threads by only modifying the `threads` property in the TC, without the need to change any application code.

Only executable TCs can define physical threads. A library TC can, however, define logical threads. An executable TC that has such a library TC as its prerequisite must map those logical threads to physical threads. Here is an example of a library TC that defines a logical thread. 

``` js
tc.threads = [ `LibraryThread` ];
```

Note that in this case the `threads` property contains a list of strings rather than a list of objects as is the case for an executable TC.

Read more about threads [here](../target-rts/threads.md).

### topCapsule
Specifies the capsule that should be automatically incarnated when the executable starts to run. Hence this property is only applicable for TCs that build executables, and for those TCs it's a mandatory property. The top capsule is the entry point of the realtime application.

If you don't specify a value for this property, the TC will build a library instead of an executable.

### unitName
Specifies the base name of the so called unit header and implementation files that are generated from the TC. By default the value of this property is `UnitName` which means that these unit files will be called `UnitName.cpp` and `UnitName.h`. The unit files contain certain information that applies to the whole unit of code that is generated from a TC. The header unit file is included by all files that are generated from the TC.

### unitSubdirectory
This property can be set to place the generated unit files (see [unitName](#unitname)) into a sub folder within the [target folder](#targetfolder). It should be a string that is valid as the name of a folder.

``` js
tc.unitSubdirectory = 'unitSubDir';
```

### userLibraries
This property is a list of user libraries that should be linked with the application. The property is only applicable for TCs that build executables.

``` js
tc.userLibraries = ["../../libs/libMyLib.a"];
```

Each library should be specified with a full or relative path so the linker can find it. If no path is provided you may need to provide a [link argument](#linkarguments) to specify the location(s) where the linker should look for the user libraries. Note that a relative path to a library is resolved against the location of the TC.

### userObjectFiles
This property is a list of user object files that should be linked with the application. The property is only applicable for TCs that build executables.

``` js
tc.userObjectFiles = ["../../objs/extra.obj"];
```

Each object file should be specified with a full or relative path so the linker can find it. If no path is provided you may need to provide a [link argument](#linkarguments) to specify the location(s) where the linker should look for the object files. Note that a relative path to an object file is resolved against the location of the TC.




The Art Compiler is a stand-alone tool which can be used for building a TC from the command-line. Using this tool makes it possible to integrate the translation of Art files into C++, and compilation of that C++ code, into your automated build process.

## Location and Launching
The Art Compiler is located in the `bin` folder of the {$product.name$} installation. It's a JAR file with the name `artcompiler.jar`.

!!! tip 
    The folder where the Art Compiler is located can be seen from the message that is printed in the Art Server output channel when the {$product.name$} extension is activated. It's located in the same folder as the Art Language Server JAR file, called `artserver.jar`.
    
    ![](images/art-server-location-printout.png)

To launch the Art Compiler you need a Java Virtual Machine (JVM). You should use the same JVM as is used for running the Art Language Server (see [Setup Java](../installing.md#setup-java)). Launch the Art Compiler with the `java` command like this:

```
java <JVM options> -jar <extension-path>/bin/artcompiler.jar <Art Compiler options>
```

Often you don't need to use any JVM option, but if the application is huge you may need to increase the memory of the JVM. Refer to the documentation of your JVM for a list of available JVM options. You may want to use the same JVM options as are used when launching the Art Language Server (see the setting [`code-rt.languageServer.jvmArgs`](../settings.md#jvm-args)), but it's not required to do so.

To test that the Art Compiler can be successfully launched you can try to invoke it without any arguments. You should see an output similar to the below:

```
C:\Users\MATTIAS.MOHLIN\testarea\install\VSCode\data\extensions\secure-dev-ops.code-realtime-ce-3.0.0\bin> java -jar artcompiler.jar
15:08:40 : INFO : Art Compiler 3.0.0-20250909_1223
15:08:40 : INFO : Copyright (C) HCL Technologies Ltd. 2022, 2025.
15:08:40 : INFO : Arguments: 
Usage: java -jar artcompiler.jar <options>
Options:
  LIST OF OPTIONS

All options with argument can be used in format <option> <argument> or <option>=<argument>.
```

## Art Compiler Options
The Art Compiler accepts options in the form of command-line arguments to `artcompiler.jar` that start with single or double dash (`-` or `--`). Many options can take an argument which then needs to be of the correct type (String, Path etc). You can specify the argument for an option either like this
```
<option> <argument>
```
or like this
```
<option>=<argument>
```

Below is a table that lists all options that are available for the Art Compiler. Each option is described in a section of its own below the table.

<p id="art_compiler_options"/>

| Option | Argument Type | 
|----------|:-------------|
| [buildConfig](#buildconfig) | String
| [buildVariants](#buildvariants) | Path
| [clean](#clean) | N/A 
| [cwd](#cwd) | Path 
| [generate](#generate) | N/A 
| [help](#help) | N/A 
| [out](#out) | Path 
| [ruleConfig](#ruleconfig) | String 
| [tc](#tc) | Path 
| [version](#version) | N/A 
| [ws](#ws) | Path 

### buildConfig
A build configuration is useful when you want to build a TC that uses [build variants](build-variants.md). It provides values for build variant settings and hence specifies a certain variant of the application to be built. Read more about build configurations [here](build-variants.md#build-configuration).

### buildVariants
Specifies a Build Variants script to use for the build. Read more about build variants [here](build-variants.md). 

### clean
If this option is set, the Art Compiler will perform a clean build by first removing the output folder that is specified by the built TC, if that folder exists (as a result of a previous build). Output folders of prerequisite TCs will be removed too. This ensures that the build will rebuild everything. 

Clean builds take longer to perform since all C++ files have to be regenerated and recompiled. Normally you don't need to do a clean build, but in some cases it may be necessary. For example, if you are using [Build Variants](build-variants.md) and have changed the [build configuration](build-variants.md#build-configuration), then a clean build is recommended to ensure that all changes are picked up by the build. If you do a clean build, and a output folder exists but for some reason cannot be deleted, then the build will fail. A typical situation when this happens is when the built executable is running because you forgot to terminate it. If the executable is running it cannot be deleted, and hence the output folder also cannot be deleted.

!!! note
    If you only want to remove binaries produced by make, and not the generated source files, you can instead run `make clean`. This makes the subsequent build slightly faster since not all C++ files need to be regenerated.

### cwd
Set the current working directory. By default this is the location from which you launch the Art Compiler. If you use a relative path in options that take a path as argument, such as [--out](#out) or [--tc](#tc), the path will be resolved against the current working directory. 

### generate
By default the Art Compiler will generate C++ files and a make file, and then build the C++ code by invoking make on the make file. If you set this option then only the files will be generated, but make will not be invoked. Usually the running of make is what takes most time when building a TC, so if you for example only is interested in getting the generated files you can save time by setting this option.

### help
Use this option to print information about the [version](#version) and all available [options](#art-compiler-options). This is the same information as is printed if launching the Art Compiler without any options. If this option is passed, all other options are ignored.

### out
Set the output folder which controls where generated files will be placed. By default it is set to the folder that contains the folder containing the built [TC](#tc). It hence by default corresponds to the workspace folder used when building from the UI. If you want to place generated files in a different location when building from the command-line you can set this option to another folder. Relative paths specified as [targetFolder](transformation-configurations.md#targetfolder) in TCs will be resolved against the specified `--out` folder.

```
--out C:\temp\artcompiler_output
```

### ruleConfig
Specifies which validation rules that should be enabled, and what severity the problems they find should have. Rules are configured using the same syntax as is used for the [`rule_config`](../art-lang/index.md#rule_config) property in an Art file. For example:

```
--ruleConfig "W0009,X7001"
```

Read more about how to configure validation rules [here](../validation.md#configuring-validation).

### tc
Specifies the [TC](transformation-configurations.md) to build. This option is mandatory, unless you only pass the [help](#help) or [version](#version) options.

The TC specified by this option corresponds to the [active](transformation-configurations.md#setting-a-transformation-configuration-as-active) TC in the IDE, and hence defines the set of all Art files (and also C++ files) to be built. The root elements in those Art files constitute the global scope, and must have unique names. This is checked by the validation rule [TC_7019](../validation.md#tc_7019_duplicatenamesinglobalscope).

### version
Use this option to print the version of the Art Compiler. This version is the same as is used for the {$product.name$} extension and can also be seen in the file `CHANGELOG.md` in the {$product.name$} installation folder. If this option is passed, all other options are ignored.

### ws
Specifies a workspace file (`.code-workspace`) which will be used for resolving paths that are relative to the workspace. It's optional to use this option and it only needs to be set if any of the built TCs contain workspace-relative paths (using [workspace related variables](transformation-configurations.md#workspace-related-variables)). Such paths can for example be used in [prerequisites](transformation-configurations.md#prerequisites).

```
--ws C:/art-comp-test/validation.code-workspace
```


## Art Compiler Steps and Messages
The Art Compiler performs its work using several sequential steps. During each step messages can be printed with a severity that is either INFO, WARNING or ERROR. Messages are printed to `stdout` with a time stamp. If at least one error is reported when performing one of the steps, the Art Compiler stops and doesn't proceed with the next step.

The following steps are performed:

1. The provided options are parsed and validated
2. The TC is evaluated, to compute the values for all TC properties that will be used for the build
3. The Art files are loaded, including `RTPredefined.art` from the {$product.name$} installation
4. The TC is validated, to detect errors and inconsistencies in TC property values
5. The Art files are validated, to check for semantic problems
6. The Art files are transformed to C++. Generated C++ files and a make file for building them are written to disk.
7. A make tool is invoked on the make file for building the C++ code into a library or executable

Note that the last step is skipped if the [generate](#generate) option is set.

## Process Return Value
The Art Compiler exits with a zero return value if no errors occur when building the TC. The value will be non-zero in case an error occured and in that case there will also be a printout explaining why the build failed. You can for example use the Art Compiler process return value if you launch it from a script that needs to know if the build was successful or not.
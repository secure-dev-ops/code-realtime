
{$product.name$} can be installed in IDEs that support Visual Studio Code extensions. This obviously includes [Visual Studio Code](https://code.visualstudio.com/) itself, but also many other IDEs such as [IBM Bob](https://bob.ibm.com/), [Cursor](https://cursor.com/), [Windsurf](https://windsurf.com/), [Eclipse Theia](https://theia-ide.org/), [DevOps Code](https://www.ibm.com/docs/en/devops-loop/latest?topic=devops-code) and others. 

!!! note 
    Before you install {$product.name$} you should check the [system requirements](#system-requirements).

!!! tip inline end "Recommendation"

    Consider using a [portable mode](#portable-mode-installation) installation of your IDE with {$product.name$} to avoid the risk that multiple installations of {$product.name$} interfere with each other.

The latest version of {$product.name$} is available on the [Visual Studio Marketplace](https://marketplace.visualstudio.com/items?itemName=secure-dev-ops.code-realtime-ce) and on the [Open VSX Registry](https://open-vsx.org/extension/secure-dev-ops/code-realtime-ce). To install that version into your IDE follow these steps:

1) Click "Extensions" in the activity bar to open the Extensions view.

![](images/extensions_in_sidebar.png)

2) Type "Code RealTime" in the search field.

3) Click the "Install" button to install the {$product.name$} extension

![](images/rtistic_ce_extension.png)

Once the installation is finished you will see {$product.name$} appear in the "Installed" section of the Extensions view:

![](images/installed_extension.png)

The screenshot above also shows that an extension for working with C/C++ has been installed. See [Setup C++ Build Tools](#setup-c-build-tools) for more information.

After you have installed {$product.name$} it's recommended to restart the IDE, or at least to perform the command **Developer: Reload Window** which is available in the Command Palette (++ctrl+shift+"P"++).

## Install from VSIX
Another way to install {$product.name$} is to use a .vsix file. This can be useful if you want to install another version than the latest. You can download .vsix files for all released versions of {$product.name$} from both the [Visual Studio Marketplace](https://marketplace.visualstudio.com/items?itemName=secure-dev-ops.code-realtime-ce) and the [Open VSX Registry](https://open-vsx.org/extension/secure-dev-ops/code-realtime-ce) (click "Version History"). Once you have downloaded the .vsix file follow these steps to install it:

1) If you already have a version of {$product.name$} installed, you can manually uninstall it first (see [Uninstall](#uninstall)). Note that this step is usually not required since the newly installed version of the extension will automatically replace the old one.

2) Open the menu of the Extensions view and select the command **Install from VSIX**. 

![](images/vsix_install.png)

3) In the file dialog that appears, select the .vsix file to install.

If the installation completes successfully you should see the following message:

![](images/vsix_installation_completed.png)

If instead the installation fails, this message will tell you the reason. One common reason for failure is that your IDE version is not compatible (i.e. too old) for {$product.name$}.

It should also be noted that it's possible to directly install any published version of {$product.name$} by using the "Install Another Version" command that is available in the context menu of an extension shown in the "Installed" section.

## Install from Docker Image
Yet another way to install {$product.name$} is to use the Docker image that is available on DockerHub: [https://hub.docker.com/r/securedevopshq/code-realtime-vscode](https://hub.docker.com/r/securedevopshq/code-realtime-vscode)

It contains everything you need to running {$product.name$}; a web-based version of Visual Studio Code ([openvscodeserver](https://github.com/gitpod-io/openvscode-server)), C++ build tools, the Clangd extension and of course the {$product.name$} extension itself.

Here is an example of a command to use for running this Docker image:

`docker run -p 4000:3000 -e isDocker=true securedevopshq/code-realtime-vscode`

The first port number should be a port that is available on your computer, and the second port number specifies the port used by the Docker container. With the command used above you can, a couple of minutes later, access {$product.name$} from a web browser at [http://localhost:4000](http://localhost:4000).

!!! note 
    The Docker image is only intended for trials and evaluations as a quick way to get started with {$product.name$}. The image may not always contain all the latest security fixes and should therefore not be used for production installations.

## Viewing Installation Information
If you are unsure about which version of {$product.name$} you have installed, you can see the version in the extension's tooltip, and the full build version is available in the page that appears if you double-click the extension:

![](images/extension_tooltip.png)

You can also see the version and the exact date of the installed {$product.name$} in the Changelog that is present on the extension's page. There you can also see what has been fixed and improved compared to older releases. Note that for Theia this information is not present on the extension's page, but you can see it if you double-click on the extension's name (the web page of the extension will then open).

![](images/extension_changelog.png)

## Portable Mode Installation
You can install multiple versions of {$product.name$} by using the portable mode of Visual Studio Code. See [Portable Mode](https://code.visualstudio.com/docs/editor/portable) for how to install Visual Studio Code in portable mode, which will allow you to install a version of {$product.name$} that won't affect other Visual Studio Code installations on the machine. Portable mode also allows to move or copy an installation from one machine to another, which makes it useful in scenarios where installs should be centralized in an organization.


## Post-Installation Configuration
After a successful installation you need to perform a few configuration steps before you can start to use {$product.name$}.

### Setup Java
{$product.name$} uses a Java language server and hence needs a Java Virtual Machine (JVM). It's required to use a JVM for Java 21 or newer. If an appropriate JVM cannot be found when the {$product.name$} extension is activated (which for example happens the first time you open an Art file), you will receive an error message.

{$product.name$} follows the steps below in priority order when it looks for an appropriate JVM to use:

1) The setting [`code-rt.languageServer.jvm`](settings.md#jvm) is examined. If it specifies a path to a JVM it will be used. You can edit this setting by invoking **File - Preferences - Settings** and then type the setting id mentioned above in the filter box.

![](images/jvm_setting.png)

2) The environment variable `JAVA_HOME` is examined. If it specifies a path to a JVM it will be used.
   
3) An attempt is made to launch the `java` command without using a path. The first JVM found in the system path, if any, will be used.

You may also need to adjust the arguments for the JVM. By default the JVM is launched with the below argument:

`-Xmx4024m`

To change the JVM arguments set the setting [`code-rt.languageServer.jvmArgs`](settings.md#jvm-args) shown in the image above.

When the {$product.name$} extension is activated information about which Java that is used is printed to the Art Server output channel.

![](images/art-server-log.png)

Here you will also see if the launching of the language server for some reason failed.

### Setup C++ Build Tools
When {$product.name$} builds generated C++ code it uses C++ build tools such as a make tool, a C++ compiler, a C++ linker etc. These tools need to be in the path when you start your IDE. If you have multiple C++ build tools installed, make sure the correct ones are present in the path before launching your IDE. For example, if you use the Microsoft C++ compiler, it's recommended to launch from a Visual Studio native tools command prompt with the correct version (e.g. 32 bit or 64 bit). Build errors caused by inconsistent versions of C++ build tools being used can be tricky to find.

### Install C++ Extension
You also need to install an extension for C/C++ development into your IDE. This is required to get good support for editing C++ files in the IDE (content assist, navigation, syntax coloring etc). Even if you can use any C/C++ extension, {$product.name$} provides the best integration with either [C/C++ for Visual Studio Code](https://code.visualstudio.com/docs/languages/cpp) or [clangd](https://clangd.llvm.org/), so you should install one of them.

## Uninstall
To uninstall {$product.name$} follow these steps:

1) Click "Extensions" in the left side-bar.

![](images/extensions_in_sidebar.png)

2) Find the {$product.name$} extension in the "Installed" section and invoke the "Uninstall" command (in Visual Studio Code the command is available in the context menu, while in Theia it shows up as a button to click).

![](images/uninstall.png)

Once the uninstallation is finished you will no longer see {$product.name$} in the "Installed" section.

## System Requirements

**IDE:** {$product.name$} can be installed in all IDEs that support Visual Studio Code extensions. Refer to the documentation of your IDE for its specific system requirements. For Visual Studio Code, they are found [here](https://code.visualstudio.com/docs/supporting/requirements).

**Java:** A Java Runtime Environment (JRE) must be [installed](#setup-java). It should be a 64 bit version supporting Java 21 or newer, for example OpenJDK 21 JRE or Oracle JDK 21.

**C++:** C++ build tools must be [installed](#setup-c-build-tools). Any C++ compiler can be used, but to use all {$product.name$} features it should support C++ 11. Precompiled TargetRTS libraries are provided for the following compilers:

* MinGW 12.2 (Windows 64 bit)
* Microsoft Visual Studio 2022, version 17 (Windows 64 and 32 bit)
* GNU 12 (Linux 64 bit)
* Clang 16 (Windows 64 bit)
* Clang 14 (macOS on x64)
* Clang 15 (macOS on AArch64)
* Clang 15 (VxWorks 7 Simulator on Windows)

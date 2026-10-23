The Art Exporter translates a UML-RT model into files that can be opened in {$product.name$}:

* UML-RT elements that have a corresponding representation in the [Art language](../art-lang/index.md) are translated to Art files. There is one Art element in each such file. For example, a UML-RT capsule is translated to an Art capsule and a UML-RT protocol is translated to an Art protocol.
* Other UML-RT elements are translated to C++ source files. There are usually two C++ files generated for each model element, one `.cpp` file and one `.h` file. For example, a UML-RT class is translated to a C++ class with declarations in a `.h` file and implementations in a `.cpp` file.

![](images/art-exporter-input-output.png)

* A TC file from {$rtist.name$} is translated into a corresponding TC file for {$product.name$}. 
* Layout information for {$rtist.name$} diagrams is translated into layout JSON files (if the `Export Diagrams` option is set).

Note the following:

1. If your UML-RT model uses UML modeling constructs which are outside the realtime subset of UML, for example use case and sequence diagrams, those parts of the model will not be exported. If you use such UML diagrams for documentation and specification purposes in {$rtist.name$} you should keep using {$rtist.name$} for those parts of your model. {$product.name$} is not intended to be (or become) a general purpose UML modeling tool.
2. {$product.name$} implements more [validation rules](../validation.md) than what {$rtist.name$} does. It's therefore not uncommon that problems will be reported when you open or build your exported model in {$product.name$}. In some cases the Art Exporter will detect such problems and then report a warning, so make sure to carefully read and understand the warnings that are reported when you export your model. In many cases the best way to handle reported problems is to fix them in the {$rtist.name$} model and then export it again. However, for some problems (especially warnings) you may instead choose to ignore them by [customizing the severity](../validation.md#configuring-validation) of the validation rules that report them.
3. {$rtist.name$} TCs may use inheritance, which is not supported in {$product.name$}. Usually it's better to use [build variants](../building/build-variants.md) than TC inheritance, and the build variants feature works the same both in {$rtist.name$} and {$product.name$}. If you export a TC that uses inheritance all inherited properties will be placed in the exported TC.
4. Export of diagram layout information is currently only supported for state and structure diagrams. Class diagrams will use automatic layout. This is a temporary limitation that will be removed in a future version of the Art Exporter.
5. The appearance of diagrams is not completely retained, especially if you have customized it in {$rtist.name$}. For example, custom fonts, images etc. will not be exported. Even if some appearance properties may be supported in a future version of {$product.name$} it's unlikely that all diagrams will ever look exactly the same in {$product.name$} as in {$rtist.name$}, due to differences in the diagram frameworks that are used. If you have certain appearance settings that are extra important for you, please [tell us](../support.md) about them.

Before you perform a model migration make sure to read the [best practises](best-practices.md) which have been gathered from already completed migration projects.

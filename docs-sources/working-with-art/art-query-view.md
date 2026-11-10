The Art Query view shows the result of running a **query** on an Art element in order to find other Art elements that are related to it. {$product.name$} provides several useful queries for finding Art elements that are defined in the Art files of your workspace. You can use these queries to

* find Art elements that are not easy to find with the regular **Find** or **Find in Files** commands
* navigate to Art elements in a more efficient way than what is possible in the Art editor or in diagrams
* get a better overview of the Art elements in your application than what is possible with the [Outline view](outline-view.md)
* get a more focused view by only looking at some of all the elements that are shown in a big state or structure diagram

To run a query, right-click in an Art file where an Art element is defined and perform the context menu command **Art Query**. All queries that can be run on the selected Art element appears:

![](images/art-queries.png)

Note that for some kinds of Art elements there may not be any applicable queries, and in that case the **Art Query** command will do nothing. See [Queries](#queries) for a list of available queries and what Art elements each query can be run on.

The result of running a query is shown in the Art Query view either as a flat list or as a hierarchical tree. Click on an Art element to navigate to its definition in an Art file. Here is an example of running the [Service Ports](#service-ports) query which lists the service ports of a capsule in a flat list.

![](images/query-flat-list.png)

The following buttons are available in the Art Query view toolbar:

* **Run Query** Runs the current query again. Use this button if you have changed some Art files and want to refresh the Art Query view with up-to-date information without having to invoke the **Art Query** command for the same query again.
* **Save As Text** Creates a text document with a textual representation of the contents of the Art Query view. You can choose to save the document as a text file, copy it into the clipboard or just keep the document open as long as you need the query result.
* **Clear** Clears the Art Query view and shows documentation about all available [queries](#queries).
* **Documentation** Shows documentation about the current query in a web browser.
* **Collapse All** This button is enabled if the query result is a hierarchical tree, and will then collapse the tree so only the root elements are shown.

You can also invoke the **Art Query** command from diagrams. Select the symbol or line that represents the Art element you want to run a query on and then press ++ctrl+space++ to open the diagram context menu. If there is at least one query that is applicable for the selected Art element, the **Art Query** command will be available.

![](images/art-query-from-diagrams.png)

Most queries give the same result regardless if they are invoked from the Art file or from a diagram. However, when a query is invoked from a diagram it gets the Art element that owns the diagram as additional context. Some queries may use this context to provide a more accurate result, for example the [Outgoing Transition Paths](#outgoing-transition-paths) query. 

## Showing Query Result Elements in a Diagram
If an element in a query result belongs to a state machine you can show the element in the state diagram of that state machine by means of a context menu command **Show in State Diagram**. For some queries this can be more useful than navigating to the Art file where the element is defined. One example is the [Outgoing Transition Paths](#outgoing-transition-paths) query. By invoking the **Show in State Diagram** command on each element in a transition path you can follow it graphically in the state diagram.

If the query result element is a [port](../art-lang/index.md#port), [part](../art-lang/index.md#part) or [connector](../art-lang/index.md#connector) you can show it in a structure diagram by means of a context menu command **Show in Structure Diagram**. For some queries this can be more useful than navigating to the Art file where the element is defined. One example is the [Connected Ports](#connected-ports) query. By invoking the **Show in Structure Diagram** command on each port in a connector path you can follow it graphically in the structure diagram.

## Cyclic Query Results
Queries that result in a hierarchical tree may contain cycles. This happens if a child Art element is the same as one of its direct or indirect parents, including the element on which the query was invoked. The Art Query view will detect such cycles by appending the string "(CYCLIC CHILDREN)" after the description of the element whose children form the cycle. You can see the cyclic children in the query result tree by invoking the context menu command **Show Cyclic Children**.

For example, the query [Capsule Parts](#capsule-parts) will produce a cyclic query result if a capsule directly or indirectly contains an optional part that is typed by the capsule itself. In the picture below this is the case for the `SubSystem` capsule which is the type of the `subSystem` part which is an indirect parent of the `parent` part. The command **Show Cyclic Children** can be used on the `parent` part to navigate to the `subSystem` part. 

![](images/cyclic-query-result.png)

## Queries
The table below lists all queries that are available. Each query is described in a section of its own below the table.

<p id="queries"/>

| Query | Applicable For | Description | 
|----------|:-------------|:-------------|
| [Capsule Parts](#capsule-parts) | Capsule | Finds the capsule parts directly or indirectly owned by a capsule
| [Fixed Capsule Parts](#fixed-capsule-parts) | Capsule | Finds the fixed capsule parts directly or indirectly owned by a capsule
| [Incoming Events on Service Ports](#incoming-events-on-service-ports) | Capsule | Finds all events a capsule can receive on its service ports
| [Internal Transitions](#internal-transitions) | State | Finds all internal transitions of a state
| [Outgoing Events on Service Ports](#outgoing-events-on-service-ports) | Capsule | Finds all events a capsule can send on its service ports
| [Redefined Elements](#redefined-elements) | State, Transition, Part, Port or Event | List the elements which are redefined by an element
| [Service Ports](#service-ports) | Capsule | Finds all service ports of a capsule
| [Outgoing Transition Paths](#outgoing-transition-paths) | State, Choice, Junction, Entry Point, Exit Point or Transition | Finds all transition paths that begin at the selected element
| [Connected Ports](#connected-ports) | Port | Finds what other ports a port is connected to in a capsule

### Capsule Parts
This query traverses the composite structure of a capsule and collects all capsule parts it contains. The query result is a tree where the root elements are the parts which are directly owned by the capsule. You can expand each capsule part in the tree to further explore the nested parts which are indirectly owned by the context capsule. 

The query result will be [cyclic](#cyclic-query-results) if an optional or plugin part is typed by one of the capsules that contain the part, directly or indirectly.

### Fixed Capsule Parts
This query traverses the composite structure of a capsule and collects all fixed capsule parts it contains. These are the capsule parts that will be automatically incarnated with one or many capsule instances (as decided by the upper multiplicity of the part) when an instance of the capsule is created. The query result is a tree where the root elements are the fixed parts which are directly owned by the capsule. You can expand each fixed capsule part in the tree to further explore the nested parts which are indirectly owned by the context capsule.

The query result will normally not be [cyclic](#cyclic-query-results), since it's not allowed to have a fixed capsule part typed by a capsule that owns the part, directly or indirectly (see the error reported by [ART_0017_circularComposition](../validation.md#art_0017_circularcomposition)). However, if this error exists in your application, the query result may be cyclic.

### Incoming Events on Service Ports
This query finds all events which a capsule can receive on its service ports. For non-conjugated ports these are in-events, while for conjugated ports they are out-events. Each reported event can be expanded to see the service port(s) where it can be received.

For [notifying ports](../art-lang/index.md#notifying-port) the events `rtBound` and `rtUnbound` are included in the query result since the TargetRTS will inject them on a notifying port when it gets bound or unbound.

### Internal Transitions
This query finds all [internal transitions](../art-lang/index.md#internal-transition) of a state (which should be a composite state; other states cannot have internal transitions). The query result is a tree where the root elements are the internal transitions, either defined locally in the state or inherited from a base state. They are ordered so that locally defined transitions come first.

For a state in a capsule state machine the internal transitions are triggered on events that arrive on ports. For each internal transition in the query result, the ports that are referenced by its triggers are listed as child nodes (sorted alphabetically). Below each port you can see the events that must be received on that port in order to trigger the internal transition. The special events `rtBound` and `rtUnbound` are also shown in the query result, but contrary to regular events you cannot navigate to them since they are implicitly defined in all protocols.

If an internal transition has a "receive-any" trigger (i.e. a trigger that uses an asterisk (`*`) for matching any received event on a port), an event `*` will appear in the query result. You can expand it to view all events the trigger can match.

![](images/query-internal-transitions-asterisk.png)

For a state in a [class state machine](../art-lang/index.md#class-with-state-machine) the internal transitions are triggered by calling trigger operations. For each internal transition in the query result, the trigger operations that may trigger it are listed as child nodes (sorted alphabetically).

### Outgoing Events on Service Ports
This query finds all events which a capsule can send on its service ports. For non-conjugated ports these are out-events, while for conjugated ports they are in-events. Each reported event can be expanded to see the service port(s) where it can be sent.

### Redefined Elements
This query can be invoked on an element that is redefining another element. Such elements are declared with the **redefine** keyword in the Art file, and are either states, transitions, ports, parts or events. The query traverses the inheritance hierarchy and reports the **redefinition chain** of the element. The first element in this chain is the element that is redefined by the redefining element. If that element is itself redefining another element, the traversal continues upwards in the inheritance hierarchy until the root element of the redefinition chain is found, i.e. an element that does not further redefine another element.

Listing all redefined elements in the Art Query view can give a better overview of how elements redefine other elements in a hierarchy of inherited state machines, composite structures or protocol.

### Service Ports
This query finds all service ports of a capsule. This includes those that are locally defined in the capsule and those that are inherited from a base capsule (unless they are redefined in the derived capsule). Excluded service ports are not included.

Service ports constitute the externally visible communication interface for a capsule, and together they define which events can be sent to the capsule, and which events the capsule can send out for other capsules to receive. To list those events use the queries [Incoming Events on Service Ports](#incoming-events-on-service-ports) or [Outgoing Events on Service Ports](#outgoing-events-on-service-ports).

### Outgoing Transition Paths
This query can be used for traversing paths of transitions in a state machine. The starting point for the traversal is a state, pseudo state or transition. The query traverses all transition paths that begin at the selected element until a state is reached. For example, if the query is invoked on a state, the root elements in the query result are the triggered transitions that leave that state. Below each such transition are the pseudo states and non-triggered transitions that also will execute, because they are part of the same compound transition. At the end of each transition path is the state that will become active when the compound transition has run to completion. 

In addition to a starting state, transition paths may also branch off at [choices, junctions](../art-lang/index.md#choice-and-junction) and [entry/exit points](../art-lang/index.md#hierarchical-state-machine). 

If you invoke the query from a selected element in a state diagram it will use the element that owns the diagram as "redefinition context". This makes it possible to express the difference between selecting an element in a base capsule, or in the derived capsule to which the state diagram belongs. For example, invoking the query on the inherited state `S` in this state machine

![](images/outgoing-transition-paths.png)

will find two outgoing transitions (one inherited and one locally defined). However, if you would invoke the query on the same state but from the state diagram of the base capsule, it would only find one outgoing transition (the one defined in the base capsule).

### Connected Ports
This query traverses the network of connectors in a capsule, starting at a selected port, to find out which other ports it is connected to. Each connector path ends with a non-service behavior port. 

One specific usecase for this query is to understand where an event that you send on a port may be received. Run the query on the port on which the event is sent, and then fully expand the query result to find the leaf nodes that represent the possible receiver ports. Ports that are traversed to reach the receiver ports are relay ports, and do not exist in the application at runtime.

For example, let's assume you send an event on a port `p3` with multiplicity 3 (see the picture below). If you don't specify a port index, the following ports will receive the event: `proto1_2`, `portX` and `p2`. However, the query result shows there is a cycle in the third connector path which should be fixed for the event to be correctly received on `p2`. The result of running this query should never be [cyclic](#cyclic-query-results) in a correct application.

![](images/connected-ports-query.png)

For each port in the query result you can see if it is a service port on a part, or not. Each port in a connector path is also assigned a numeric level which specify the number of parts that were traversed to reach the port. A positive level means traversal of connectors in the "outwards" direction, and a negative level means traversal in the "inwards" direction. Ports found at the same level in the capsule's composite structure as the selected port have no level shown. 

If you invoke the query from a selected port in a structure diagram you can use the context menu command **Show in Structure Diagram** on each port in the query result for following a path of connectors visually in the diagram.

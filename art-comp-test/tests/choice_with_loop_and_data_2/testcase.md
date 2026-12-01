---
group: cpp_code_generation
---
Test that cyclic dependencies between choices do not break datatype computation for valid execution paths. An incoming edge can belong to a cycle while still carrying the event with data that legitimately reaches the current choice and should be considers for all its outgoing chains.

For example,

![](stateDiagram.png)

A --> B, B --> A forms a cycle, but A --> B --> T is a valid chain for which datatype should be computed properly.

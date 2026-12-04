---
group: cpp_code_generation
---
Test that CALLSUPER macro works correctly when redefined transitions in derived capsules call the base capsule's transition actions. This test validates that:
- A base capsule `CCBaseCaps` defines a transition `t1` with a trigger on the `funcPort.clean` event
- A derived capsule `CCDerived` redefines the same transition with multiple triggers (`add`, `clean`, and wildcard `*`)
- The redefined transition uses `CALLSUPER` to invoke the base capsule's transition action

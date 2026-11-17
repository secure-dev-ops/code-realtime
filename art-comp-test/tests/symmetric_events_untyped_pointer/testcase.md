---
group: cpp_code_generation
---
This test case covers symmetric events with `void*` as data parameter. Since such events can carry a data value of any type, but also no data value, the code generator must handle them slightly differently compared to other symmetric events, to avoid that generated event functions conflict with each other.
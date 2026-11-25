---
group: cpp_code_generation
---
Test use of conditional compilation macros. The code generator parses C++ files to look for C++ attributes such as [[rt::auto_descriptor]] which require code generation. For definitions inside conditional compilation (`#if defined(XXX)`, `#ifdef YYY`, `#ifndef ZZZ`) code generator should still generate type descriptors, but they should be included under the same conditional compilation statements.

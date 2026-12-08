---
group: cpp_code_generation
steps: clean, generate-build
ac_output: ERROR_:_Build process finished with error code
ac_output 1: error[^\r\n]*(CALLSUPER[^\r\n]*(was not declared|undeclared identifier)|undeclared identifier[^\r\n]*CALLSUPER)
---
Test that using CALLSUPER in a wildcard trigger guard without a matching inherited guard fails the C++ build. This test validates that:
- A base capsule `CCBaseCaps` defines a transition `t1` with a trigger on the `funcPort.clean` event
- A derived capsule `Top` redefines the same transition with multiple triggers (`add`, `clean`, and wildcard `*`)
- The redefined `clean` trigger guard uses `CALLSUPER` to invoke the base capsule's trigger guard
- The wildcard trigger guard also uses `CALLSUPER`, but the base capsule has no wildcard trigger guard
- The build must return a non-zero exit code and report an undeclared `CALLSUPER`, accepting GCC, MSVC, and Clang diagnostic wording; runtime execution is skipped

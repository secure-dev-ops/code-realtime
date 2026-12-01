---
group: cpp_code_generation
---
Choice has guarded transitions that form a loop and are triggered by event with data. In this case transition and guard function `rtdata` parameter should not be `const void*`, but datatype defined with the trigger.

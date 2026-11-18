---
group: validation
steps: generate
ac_output match1: WARNING[0042]|7:5|connector (6)|both its
ac_output match1a: connector end|4|7:16
ac_output match1b: connector end|4|7:24
ac_output match2: WARNING[0039]|25:9|only 3 connections|p2|Top|4 connections
ac_output match2a: connect more|p2|D|4:9
ac_output match2b: inherited port|p2|6:19
ac_output match2c: decrease|p2|6:19
ac_output match2d: connector present|D|3 connections|27:25
ac_output match3: WARNING[0039]|26:19|only 3 connections|p1|7 connections
ac_output match3a: connect more|p1|D|25:9
ac_output match3b: decrease|p1|26:19
ac_output match3c: connector present|D|3 connections|27:33
ac_output match4: WARNING[0042]|29:5|connector (8)|one of its
ac_output match4a: connector end|4|29:22

---
Test validation rule `ART_0042_connectorMultiplicityIssue`.

Model note for structure diagrams:
- Capsule `D` redefines inherited connector `c` from `Top`.
- The redefined connector and inherited connector ends should be resolved correctly in the structure model.

Structure diagram rendering expectations for capsule `D`:
- Redefined connectors should use the `-..-` line style (same style as redefined transitions).
- Excluded connectors should use the `xxxx` line style (same style as excluded transitions).
- The existing diagram setting `Show excluded elements` should control visibility of excluded connectors too.
- Add a diagram setting `Show connector names` (default: off) to control whether connector names are shown in the structure diagram.

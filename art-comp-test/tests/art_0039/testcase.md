---
group: validation
steps: generate
ac_cmd_args: --ruleConfig W0039
ac_output match1: WARNING[0039]|7:10|p1|ping
ac_output match1a: connector|missing|Top|6:9
ac_output match2: WARNING[0039]|8:5|p2|pong
ac_output match2a: connector|missing|Top|6:9
ac_output match3: WARNING[0039]|10:19|1 connection|topP1|allows 2 connections
ac_output match3a: possible solution|connect more|topP1|Top|6:9
ac_output match3b: possible solution: decrease the multiplicity of the port|topP1|10:19
ac_output match3c: connector|Top|13:24
ac_output match4: WARNING[0039]|11:19|2 connections|topP2|only 1 connection
ac_output match4a: connector|Top|2 connections|13:13
ac_output match5: WARNING[0039]|42:10|only 7 connections|p|inner2|allow 8 connections
ac_output match5a: possible solution|decrease the multiplicity of the port|p|31:27
ac_output match5b: possible solution|connect more|p|Pinger|39:9
ac_output match5c: possible solution|decrease the multiplicity of the part|inner2|42:10
ac_output match5d: connector|Pinger|3 connections|46:13
ac_output match5e: connector|Pinger|4 connections|48:13
ac_output match6: WARNING[0039]|45:19|4 connections|px|only 3 connections
ac_output match6a: connector|Pinger|4 connections|46:21
ac_output match7: WARNING[0039]|47:19|5 connections|px2|only 4 connections
ac_output match7a: connector|Pinger|5 connections|48:22

ac_output match8: WARNING[0039]|art_0039_inheritance.art|34:9|only 1 connection|p0|other|inherited from 'Base'|allow 2 connections
ac_output match8a: possible solution|decrease the multiplicity of the port|p0|6:27
ac_output match8b: possible solution|connect more|p0|Derived|18:9
ac_output match8c: inherited part 'other'|20:16|
ac_output match8d: connector|Base|21:27|
ac_output match9: WARNING[0039]|35:19|2 connections|p1|only 1 connection
ac_output match9a: connector|Base|21:13|

ac_output match10: WARNING[0039]|art_0039_inheritance2.art|1:9|6 connections|p|inner|inherited from 'Pinger'|only 1 connection
ac_output match10a: inherited part|inner|41:10
ac_output match10b: connector|Pinger|6 connections|43:13
ac_output match11: WARNING[0039]|2:18|only 1 connection|p1|allows 6 connections
ac_output match11a: possible solution|connect more|p1|SubPinger|1:9
ac_output match11b: possible solution|decrease the multiplicity of the port|p1|2:18
ac_output match11c: connector|Pinger|43:21
---
Test validation rule `ART_0039_portPartMultiplicityMismatch`.

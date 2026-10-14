---
group: validation
steps: generate
ac_cmd_args: --ruleConfig E0025
ac_output match1: ERROR[0025]|7:10|part 'ping'|'unwired_port1'
ac_output match1a: unexpected connector|12:13
ac_output match2: ERROR[0025]|8:5|part 'pong'|'unwired_port2'
ac_output match2a: unexpected connector|12:37
ac_output match3: WARNING[0039]|10:10|p1|a
ac_output match3a: a connector is missing|Top|6:9
ac_output match4: ERROR[0025]|14:35|unwired_port1
ac_output match4a: unexpected connector|16:13
ac_output match5: ERROR[0025]|15:37|unwired_port2
ac_output match5a: unexpected connector|16:32
ac_output match6: ERROR[0025]|18:27|unwired_port3
ac_output match6a: unexpected connector|24:26
ac_output match7: WARNING[0039]|35:18|p2
ac_output match7a: a connector is missing|Pinger|32:9
ac_output match8: ERROR[0025]|53:27|p1
ac_output match8a: unexpected connector|55:13

ac_output match9: ERROR[0025]|16:9|part 'ping'|B|'unwired_port1'
ac_output match9a: unexpected connector|8:13
ac_output match10: WARNING[0039]|16:9|p2|ping|inherited|B
ac_output match10a: a connector is missing|B|1:9
ac_output match10b: inherited part 'ping'|6:10
ac_output match11: ERROR[0025]|16:9|part 'pong'|inherited|B|'unwired_port2'
ac_output match11a: unexpected connector|8:37
ac_output match12: ERROR[0025]|16:9|unwired_port1|inherited|B
ac_output match12a: unexpected connector|4:13
ac_output match13: ERROR[0025]|16:9|unwired_port2|inherited|B
ac_output match13a: unexpected connector|4:32
---
Test validation rule `ART_0025_portConnectionError`.

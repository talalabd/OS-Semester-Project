# Engine input/output protocol

The Python GUI sends UTF-8 text to the executable's standard input.

First line:
`RUN|algorithm|initial_head|cylinder_count|aging_threshold|cache_capacity`

Each following request line:
`REQ|id|process_id|cylinder|arrival_time|priority|deadline|operation`

Operation is `READ` or `WRITE`. Fields must not contain `|`.

Output:
- `ROW|id|process_id|cylinder|start_time|finish_time|wait_time|seek|cache_hit|state`
- `METRIC|completed|total_seek|average_wait|average_turnaround|throughput|deadline_misses|cache_hits|cache_requests|interrupts`
- `END`

The GUI parses this output. Keep the protocol stable when integrating member work.

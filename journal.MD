## Journal

### 22-12-2026 
- Adding parsing for order modification related messages by hand. Will let copilot add the implementation for the rest of parsing.
- Thinking of reducing overhead by removing the memcpy calls(might need them later after orderbook has been implemented).
- Plan to run profiling to find hotspots and optimisie the parser.
- Fixed endianess conversion, memory access offsets wrong by one byte after header parsing, and usage of floats instead of uint32_t since the prices are scaled integers and not floats.
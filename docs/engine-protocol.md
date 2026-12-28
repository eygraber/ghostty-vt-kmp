# Engine protocol

`ghostty-vt-engine` runs one terminal in its own process, so a crash of the terminal does not end the caller. It gives
snapshots that `GhosttyVtTerminal.restore` accepts. It drops the replies of the terminal and shows no images.

The process reads commands from its input and writes answers to its output. It ends with status 0 when its input closes.
A command that breaks the protocol ends it with status 2, an output failure with 3, and a memory failure with 4.

A message has a type (1 byte), the length of the payload (4 bytes), and the payload. All numbers are little-endian. A
command has at most 16 MiB.

## Commands

| Type | Name     | Payload                                                                                                 |
|------|----------|---------------------------------------------------------------------------------------------------------|
| 1    | Start    | Columns, rows, cell width, cell height (2 bytes each), scrollback lines (4 bytes). It must come first.  |
| 2    | Write    | Output of the program                                                                                   |
| 3    | Resize   | Columns, rows, cell width, cell height (2 bytes each)                                                   |
| 4    | Compress | Empty. It lowers the memory of the scrollback.                                                          |
| 5    | Snapshot | Empty. The process holds at most 4 snapshots.                                                           |
| 6    | Read     | Snapshot id (4 bytes), offset (8 bytes), length (4 bytes, at most 1 MiB)                                |
| 7    | Free     | Snapshot id (4 bytes)                                                                                   |

## Answers

| Type | Name           | Payload                                                                                         |
|------|----------------|-------------------------------------------------------------------------------------------------|
| 0x81 | Hello          | Snapshot format (2 bytes), version of libghostty-vt (UTF-8). It is the first answer.            |
| 0x82 | Snapshot taken | Snapshot id (4 bytes), length (8 bytes), end of the ready part (8 bytes)                        |
| 0x83 | Data           | Snapshot id (4 bytes), offset (8 bytes), bytes                                                  |
| 0x84 | Title          | The new title (UTF-8)                                                                           |
| 0x85 | Error          | The type of the command that failed (1 byte)                                                    |

# Frame format

`GhosttyVtTerminal.frame` and `GhosttyVtTerminal.historyRows` give a view of a byte buffer. The native library fills the
buffer once for each call, so a frame crosses the native boundary one time and allocates nothing for each cell.

A change of this layout is a breaking change of the library.

- The numbers are in the byte order of the platform. `GhosttyVtFrameBytes` reads them.
- A color is `0xFFRRGGBB`. It is 0 when no color is set.
- Text is UTF-8, with zeros after it up to a multiple of 4 bytes. The length does not count the zeros.

## Frame

| Offset | Size | Value                                                                          |
|--------|------|--------------------------------------------------------------------------------|
| 0      | 2    | Columns                                                                        |
| 2      | 2    | Rows                                                                           |
| 4      | 1    | Changes, a `GhosttyRenderStateDirty`                                           |
| 5      | 1    | Screen, a `GhosttyTerminalScreen`                                              |
| 6      | 1    | Cursor shape, a `GhosttyCursorStyle`                                           |
| 7      | 1    | Cursor flags: 1 visible, 2 blinking, 4 in the viewport, 8 password, 16 on the tail of a wide cell |
| 8      | 2    | Cursor column                                                                  |
| 10     | 2    | Cursor row                                                                     |
| 12     | 4    | Foreground color                                                               |
| 16     | 4    | Background color                                                               |
| 20     | 4    | Cursor color                                                                   |
| 24     | 4    | Modes: 1 application cursor keys, 2 application keypad, 4 bracketed paste, 8 focus reporting, 16 mouse tracking, 32 alternate scroll, 64 synchronized output, 128 reverse colors |
| 28     | 4    | Rows of the scrollbar                                                          |
| 32     | 4    | Offset of the viewport in the scrollbar                                        |
| 36     | 4    | Rows of the viewport in the scrollbar                                          |
| 40     | 2    | Number of row records                                                          |
| 42     | 2    | Length of the title                                                            |
| 44     | 4    | Bells after the last frame                                                     |
| 48     | 2    | Number of command records                                                      |
| 50     | 2    | Flags: 1 the shell marks its prompts                                           |
| 52     | 2    | Length of the working directory                                                |
| 54     | 2    | 0                                                                              |
| 56     | 4    | Matches of the search                                                          |
| 60     | 4    | Index of the selected match, or `0xFFFFFFFF`                                   |
| 64     | 2    | Search flags: 1 a search is active, 2 it has seen the whole terminal           |
| 66     | 2    | 0                                                                              |
| 68     |      | Title, working directory, command records, row records, image list             |

## Command record

A command that the shell integration marks (OSC 133) enclose, and that is in the viewport.

| Offset | Size | Value                             |
|--------|------|-----------------------------------|
| 0      | 4    | Id, for `commandOutput`           |
| 4      | 2    | First row                         |
| 6      | 2    | Last row                          |
| 8      | 1    | 0 while it runs, 1 after it ended |
| 9      | 1    | 1 when it has an exit code        |
| 10     | 2    | 0                                 |
| 12     | 4    | Exit code                         |

## Row record

| Offset | Size | Value                                                                              |
|--------|------|------------------------------------------------------------------------------------|
| 0      | 2    | Row                                                                                |
| 2      | 2    | Flags: 1 wrapped, 2 continues the row above, 4 selected, 8 prompt, 16 continues a prompt |
| 4      | 2    | First selected column                                                              |
| 6      | 2    | Last selected column                                                               |
| 8      | 2    | Number of cells                                                                    |
| 10     | 2    | Number of links                                                                    |
| 12     |      | Cells, then the extra codepoints of all cells in order, then links                 |

A cell has 20 bytes:

| Offset | Size | Value                                                                                         |
|--------|------|-----------------------------------------------------------------------------------------------|
| 0      | 4    | First codepoint, or 0 for an empty cell                                                       |
| 4      | 4    | Foreground color                                                                              |
| 8      | 4    | Background color                                                                              |
| 12     | 4    | Underline color                                                                               |
| 16     | 2    | Bits 0-7 `GhosttyStyleFlags`, bits 8-10 `GhosttySgrUnderline`, bit 11 a match of the search, bit 12 the selected match |
| 18     | 1    | Width, a `GhosttyCellWide`                                                                    |
| 19     | 1    | Number of extra codepoints, 4 bytes each                                                      |

A link has its first column (2 bytes), its last column (2 bytes), the length of its URI (4 bytes), and the URI.

## Image list

The list starts with flags (2 bytes) and the number of placements (2 bytes). Without flag 1, the placements are the
same as in the last frame, and the list is empty. A placement has 18 numbers of 4 bytes:

image id, placement id, generation (low, then high), layer (a `GhosttyImageLayer`), z, column, row, columns, rows,
offset in the cell (x, y), size in pixels (width, height), source rectangle (x, y, width, height)

`GhosttyVtTerminal.image` gives the pixels of an image id. The pixels change only with the generation.

## History rows

The number of row records (4 bytes), and then the row records.

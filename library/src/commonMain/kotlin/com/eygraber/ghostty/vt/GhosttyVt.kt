package com.eygraber.ghostty.vt

/** The entry point to libghostty-vt, the terminal emulator core of Ghostty. */
public object GhosttyVt {
  private val isSystemReady: Boolean by lazy(::initNativeSystem)

  /**
   * The version of the snapshot format. A terminal restores a snapshot only from a build with the same version.
   */
  public val snapshotFormat: Int by lazy(::nativeSnapshotFormat)

  /** Whether this build of libghostty-vt decodes images of the Kitty graphics protocol. */
  public val hasKittyGraphics: Boolean by lazy(::nativeHasKittyGraphics)

  /**
   * Opens a terminal. The caller owns it and must close it.
   *
   * @param cellWidthPx The width of a cell that the terminal reports to the program in it.
   * @param cellHeightPx The height of a cell that the terminal reports to the program in it.
   */
  public fun openTerminal(
    columns: Int,
    rows: Int,
    cellWidthPx: Int,
    cellHeightPx: Int,
    scrollbackLines: Int,
  ): GhosttyVtTerminal {
    requireGrid(columns = columns, rows = rows)
    require(scrollbackLines >= 0) { "scrollbackLines must not be negative" }
    check(isSystemReady) { "Could not set up libghostty-vt" }
    return GhosttyVtTerminal(
      openNativeTerminal(
        columns = columns,
        rows = rows,
        cellWidthPx = cellWidthPx,
        cellHeightPx = cellHeightPx,
        scrollbackLines = scrollbackLines,
      ),
    )
  }
}

internal fun requireGrid(columns: Int, rows: Int) {
  require(columns in GRID_RANGE) { "columns must be in $GRID_RANGE, but it is $columns" }
  require(rows in GRID_RANGE) { "rows must be in $GRID_RANGE, but it is $rows" }
}

private val GRID_RANGE = 1..0xFFFF

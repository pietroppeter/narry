// One generation of the Game of Life, for a GPU. It is called once for each cell, reads the board, and writes one cell of the next.
@group(0) @binding(0) var<uniform> size: vec2u;                     // how many columns and rows
@group(0) @binding(1) var<storage, read> board: array<u32>;         // the generation that is there
@group(0) @binding(2) var<storage, read_write> next: array<u32>;    // the one after it

fn cell(x: u32, y: u32) -> u32 {
  return board[(y % size.y) * size.x + x % size.x];                 // past an edge is the opposite one
}

@compute @workgroup_size(8, 8) fn item(@builtin(global_invocation_id) at: vec3u) {
  if (at.x >= size.x || at.y >= size.y) { return; }
  var nine = 0u;                                                    // the cell and its eight neighbours
  for (var down = 0u; down < 3u; down++) {
    for (var right = 0u; right < 3u; right++) {
      nine += cell(at.x + size.x + right - 1u, at.y + size.y + down - 1u);
    }
  }
  let lives = nine == 3u || (nine == 4u && cell(at.x, at.y) == 1u);
  next[at.y * size.x + at.x] = select(0u, 1u, lives);
}

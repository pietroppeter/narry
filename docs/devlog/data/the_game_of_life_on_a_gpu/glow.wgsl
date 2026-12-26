// The trail of the picture: 1 where a cell is alive, and a little less at each picture after it has died.
@group(0) @binding(0) var<uniform> size: vec2u;
@group(0) @binding(1) var<storage, read> board: array<u32>;
@group(0) @binding(2) var<storage, read_write> glow: array<f32>;

@compute @workgroup_size(8, 8) fn item(@builtin(global_invocation_id) at: vec3u) {
  if (at.x >= size.x || at.y >= size.y) { return; }
  let i = at.y * size.x + at.x;
  glow[i] = select(glow[i] * 0.94, 1.0, board[i] == 1u);
}

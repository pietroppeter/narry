// The shader that paints the board: it is called once for each pixel, and looks up the cell that lies there.
struct Frame {
  size: vec2f,      // columns and rows of the board
  canvas: vec2f,    // width and height of the picture, in pixels
  closer: vec4f,    // how many times enlarged, around the middle
  dead: vec4f,      // the colours
  trail: vec4f,
  alive: vec4f,
}
@group(0) @binding(0) var<uniform> frame: Frame;
@group(0) @binding(1) var<storage, read> board: array<u32>;
@group(0) @binding(2) var<storage, read> glow: array<f32>;

@vertex fn corner(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32(i & 1u) * 4.0 - 1.0, f32(i >> 1u) * 4.0 - 1.0, 0.0, 1.0);
}

@fragment fn pixel(@builtin(position) place: vec4f) -> @location(0) vec4f {
  let at = ((place.xy / frame.canvas - 0.5) / frame.closer.x + 0.5) * frame.size;
  let cell = vec2u(clamp(at, vec2f(0.0), frame.size - 1.0));
  let i = cell.y * u32(frame.size.x) + cell.x;
  let past = mix(frame.dead, frame.trail, glow[i] * glow[i] * 0.75);
  // a thin line between the cells, when they are large enough for one
  let wide = frame.canvas.x / frame.size.x * frame.closer.x;
  let edge = any(fract(at) * wide < vec2f(1.0)) && wide > 7.0;
  return select(select(past, frame.alive, board[i] == 1u), mix(past, frame.trail, 0.18), edge);
}

// The painter: colours for what the kernel saw. A picture that is older than the view is moved and stretched to where it belongs.
struct Sheet {
  canvas: vec2f, seen: vec2f,          // pixels of the canvas and of the picture
  shift: vec2f, ratio: f32, colours: f32,
}
@group(0) @binding(0) var<uniform> sheet: Sheet;
@group(0) @binding(1) var<storage, read> seen: array<vec4f>;

@vertex
fn corner(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32(i & 1u) * 4.0 - 1.0, f32(i >> 1u) * 4.0 - 1.0, 0.0, 1.0);
}

// The palettes: four colours in a ring for the bands, and one for the points that stay.
const rings = array<vec3f, 15>(RINGS);

fn colour(p: vec4f) -> vec3f {
  let which = u32(sheet.colours);
  if (p.x < 0.0) { return rings[5u * which + 4u]; }
  let place = fract(BANDS) * 4.0;
  let i = u32(place);
  let t = smoothstep(0.0, 1.0, place - f32(i));
  var c = mix(rings[5u * which + i], rings[5u * which + (i + 1u) % 4u], t);
  if (which == 0u) {                    // snow, lit by a low sun from the upper left
    let light = clamp((dot(p.zw, vec2f(-0.7071, 0.7071)) + 1.2) / 2.2, 0.0, 1.0);
    c *= 0.42 + 0.58 * light;
  }
  return mix(rings[5u * which + 4u], c, clamp(0.25 + 0.75 * sqrt(p.y), 0.0, 1.0));   // the finest threads, thinner than a pixel, stay visible
}

fn at(x: i32, y: i32) -> vec3f {
  let w = i32(sheet.seen.x); let h = i32(sheet.seen.y);
  return colour(seen[clamp(y, 0, h - 1) * w + clamp(x, 0, w - 1)]);
}

@fragment
fn pixel(@builtin(position) place: vec4f) -> @location(0) vec4f {
  let p = (place.xy - 0.5 * sheet.canvas) * sheet.ratio + sheet.shift + 0.5 * sheet.seen;
  if (any(p < vec2f(0.0)) || any(p > sheet.seen)) { return vec4f(rings[5u * u32(sheet.colours) + 4u], 1.0); }
  if (sheet.ratio == 1.0) { return vec4f(at(i32(floor(p.x)), i32(floor(p.y))), 1.0); }
  let q = p - 0.5;
  let i = vec2i(floor(q));
  let t = fract(q);
  return vec4f(mix(mix(at(i.x, i.y), at(i.x + 1, i.y), t.x), mix(at(i.x, i.y + 1), at(i.x + 1, i.y + 1), t.x), t.y), 1.0);
}

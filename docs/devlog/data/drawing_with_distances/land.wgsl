// The landscape of the post "Drawing with distances": one function that says how far a point is from everything there is, `land`,
// and a ray that walks by it. Written for the post, from what is common knowledge of this craft. Lengths are in metres, y is up,
// and the snowman stands at the origin.
struct Frame {
  size: vec2f,      // the picture's width and height, in pixels
  turn: f32,        // where the eye stands on its circle around the snowman, in radians
  lift: f32,        // how high the eye is above the snow
  sun: f32,         // how high the sun stands, in degrees: below 0 it is night
  layer: f32,       // what the picture shows: 1 to 7, and 7 is all of it
  steps: f32,       // how many steps a ray may take
  soft: f32,        // how softly the balls of the snowman are joined
  spare: array<vec4f, 2>,
}
@group(0) @binding(0) var<uniform> frame: Frame;

const water = -0.75;
const far = 260.0;

// ---- shapes: how far is the point p from me?

fn ball(p: vec3f, r: f32) -> f32 { return length(p) - r; }

fn box(p: vec3f, half: vec3f) -> f32 {
  let q = abs(p) - half;
  return length(max(q, vec3f(0.0))) + min(max(q.x, max(q.y, q.z)), 0.0);
}

// Stands on y = 0, with its point at y = high: the space under a slanted side and above the floor.
fn cone(p: vec3f, high: f32, wide: f32) -> f32 {
  let side = normalize(vec2f(high, wide));
  return max(dot(vec2f(length(p.xz), p.y - high), side), -p.y);
}

// A stick from a to b.
fn stick(p: vec3f, a: vec3f, b: vec3f, r: f32) -> f32 {
  let along = clamp(dot(p - a, b - a) / dot(b - a, b - a), 0.0, 1.0);
  return length(p - a - along * (b - a)) - r;
}

fn softJoin(a: f32, b: f32, k: f32) -> f32 {
  let near = max(k - abs(a - b), 0.0) / k;
  return min(a, b) - near * near * k / 4.0;
}

// ---- the ground: a height for each place, from a few waves

fn ridge(x: f32) -> f32 { return 1.0 - abs(sin(x)); }

fn height(x: f32, z: f32) -> f32 {
  let r = sqrt(x * x + z * z);
  let small = 0.10 * sin(0.5 * x + 0.3 * z) + 0.08 * sin(0.7 * z - 0.2 * x + 1.0);
  let hills = smoothstep(9.0, 42.0, r) * (2.6 + 1.7 * sin(0.13 * x + 0.06 * z + 1.0) + 1.4 * sin(0.12 * z - 0.08 * x));
  let lake = 3.6 * exp(-((x - 3.0) * (x - 3.0) + (z - 25.0) * (z - 25.0)) / 130.0);
  let peaks = 17.0 * ridge(0.031 * x + 0.012 * z + 0.4) + 11.0 * ridge(0.043 * z - 0.027 * x + 1.1)
    + 5.0 * ridge(0.09 * x + 0.07 * z) + 2.2 * ridge(0.21 * z - 0.16 * x) + 0.9 * ridge(0.45 * x + 0.31 * z);
  return small + hills - lake + smoothstep(55.0, 150.0, r) * peaks;
}

// The height above the ground is more than the distance to it where the ground is steep, so only a part of it is a safe step.
fn ground(p: vec3f) -> f32 {
  return (p.y - height(p.x, p.z)) * mix(0.75, 0.5, smoothstep(50.0, 90.0, length(p.xz)));
}

// ---- what stands on it

fn snowman(p: vec3f, k: f32) -> f32 {
  let two = softJoin(ball(p - vec3f(0.0, 0.62, 0.0), 0.75), ball(p - vec3f(0.0, 1.62, 0.0), 0.52), k);
  return softJoin(two, ball(p - vec3f(0.0, 2.36, 0.0), 0.36), k);
}

fn nose(p: vec3f) -> f32 { return cone(vec3f(p.x, -0.3 - p.z, p.y - 2.36), 0.5, 0.075); }

fn coal(p: vec3f) -> f32 {
  let eyes = ball(vec3f(abs(p.x) - 0.13, p.y - 2.48, p.z + 0.33), 0.045);
  let buttons = min(ball(p - vec3f(0.0, 1.85, -0.47), 0.05), ball(p - vec3f(0.0, 1.55, -0.53), 0.05));
  return min(eyes, buttons);
}

fn arms(p: vec3f) -> f32 {
  let q = vec3f(abs(p.x), p.y, p.z);
  return min(stick(q, vec3f(0.42, 1.75, 0.0), vec3f(1.25, 2.2, -0.1), 0.035), stick(q, vec3f(1.0, 2.06, -0.07), vec3f(1.12, 2.36, -0.05), 0.025));
}

// The cabin has its own origin, and is turned a little.
fn atCabin(p: vec3f) -> vec3f {
  let q = p - vec3f(9.5, 0.1, 8.5);
  return vec3f(0.8 * q.x - 0.6 * q.z, q.y, 0.6 * q.x + 0.8 * q.z);
}
fn slope(q: vec3f) -> f32 { return 0.6 * abs(q.z) + 0.8 * (q.y - 3.5); }
fn walls(q: vec3f) -> f32 { return max(box(q - vec3f(0.0, 1.5, 0.0), vec3f(2.1, 2.0, 1.6)), slope(q) + 0.1); }
fn roof(q: vec3f) -> f32 {
  let slab = max(max(abs(slope(q)) - 0.14, abs(q.x) - 2.5), 1.95 - q.y);
  return min(slab, box(q - vec3f(1.2, 3.4, 0.5), vec3f(0.22, 0.7, 0.22)));
}

// One tree in every square of 6 by 6 metres. The tree of this square is measured, and the others are at least as far as the
// border of the square and 0.7 metres more, because no tree comes nearer than that to its border.
// Two numbers: the tree of this square, and how far any other is at least.
fn trees(p: vec3f) -> vec2f {
  let square = floor(p.xz / 6.0 + 0.5);
  let at = p.xz - 6.0 * square;
  let others = max(max(3.0 - max(abs(at.x), abs(at.y)) + 0.7, p.y - 13.0), 14.7 - length(p.xz));
  let a = sin(square.x * 2.4 + square.y * 5.7);
  let b = sin(square.x * 4.1 - square.y * 3.3 + 1.0);
  let foot = 6.0 * square + vec2f(a, b);
  let base = height(foot.x, foot.y);
  let r = length(foot);
  if (r < 16.0 || r > 75.0 || base < 0.3 || a + b < -0.7) { return vec2f(1e9, others); }
  let high = 3.2 + 0.9 * b;
  let q = vec3f(p.x - foot.x, p.y - base, p.z - foot.y);
  let one = min(cone(q - vec3f(0.0, 0.3, 0.0), 0.62 * high, 1.25),
    min(cone(q - vec3f(0.0, 0.3 + 0.28 * high, 0.0), 0.5 * high, 1.0), cone(q - vec3f(0.0, 0.3 + 0.55 * high, 0.0), 0.42 * high, 0.72)));
  return vec2f(one, others);
}

// ---- everything: the distance is the smallest of all

// Two numbers again: how far a step may safely go, and the nearest thing that was really measured.
fn measure(p: vec3f, k: f32) -> vec2f {
  let q = atCabin(p);
  let t = trees(p);
  let snow = softJoin(ground(p), snowman(p, k), 0.35);
  let small = min(nose(p), min(coal(p), arms(p)));
  let real = min(min(snow, t.x), min(small, min(walls(q), roof(q))));
  return vec2f(min(real, t.y), real);
}

fn land(p: vec3f, k: f32) -> f32 { return measure(p, k).x; }

// ---- a ray walks: as far as nothing can be hit, then it asks again

struct Walk { gone: f32, steps: i32, met: bool }

fn walk(start: vec3f, way: vec3f, most: i32) -> Walk {
  var gone = 0.0;
  var steps = 0;
  var free = 0.0;
  while (steps < most && gone < far) {
    free = land(start + gone * way, frame.soft);
    if (free < 0.0007 * gone + 0.0005) { return Walk(gone, steps, true); }
    gone += free;
    steps += 1;
  }
  // out of steps: a ray that was creeping along something has met it, or near enough
  return Walk(gone, steps, gone < far && free < 0.01 * gone);
}

// Which way the surface faces: the way in which the distance grows fastest.
fn facing(p: vec3f, e: f32) -> vec3f {
  let x = vec3f(e, 0.0, 0.0);
  let y = vec3f(0.0, e, 0.0);
  let z = vec3f(0.0, 0.0, e);
  let k = frame.soft;
  return normalize(vec3f(land(p + x, k) - land(p - x, k), land(p + y, k) - land(p - y, k), land(p + z, k) - land(p - z, k)));
}

// A second ray, towards the lamp. It is stopped, or it passes: and the nearer it passed, the less light comes through.
fn shadow(start: vec3f, lamp: vec3f) -> f32 {
  var light = 1.0;
  var gone = 0.03;
  for (var i = 0; i < 60; i++) {
    let free = measure(start + gone * lamp, frame.soft);
    light = min(light, 14.0 * free.y / gone);
    if (light < 0.005 || gone > 70.0) { break; }
    gone += clamp(free.x, 0.03, 6.0);
  }
  return smoothstep(0.0, 1.0, clamp(light, 0.0, 1.0));
}

// In a corner the distance grows more slowly than the way you go from the surface, and little of the sky is seen there.
fn openness(p: vec3f, n: vec3f) -> f32 {
  let here = land(p, frame.soft);
  let near = (land(p + 0.15 * n, frame.soft) - here) / 0.15;
  let more = (land(p + 0.6 * n, frame.soft) - here) / 0.6;
  return clamp(0.25 + 0.4 * near + 0.45 * more, 0.0, 1.0);
}

// ---- light and colour

fn sunWay() -> vec3f {
  let up = radians(frame.sun);
  return vec3f(-0.5 * cos(up), sin(up), 0.866 * cos(up));
}
const moonWay = vec3f(0.48, 0.6, -0.64);
fn day() -> f32 { return smoothstep(-7.0, 12.0, frame.sun); }
fn sunLight() -> vec3f {
  return smoothstep(-1.5, 5.0, frame.sun) * mix(vec3f(1.7, 0.70, 0.30), vec3f(1.45, 1.31, 1.08), smoothstep(0.0, 28.0, frame.sun));
}
fn moonLight() -> vec3f { return (1.0 - smoothstep(-8.0, -1.0, frame.sun)) * vec3f(0.13, 0.17, 0.27); }

// `lamps` is 1 to see the sun, the moon and the stars too, and 0 for the colour of the air.
fn sky(way: vec3f, lamps: f32) -> vec3f {
  let up = max(way.y, 0.0);
  let night = mix(vec3f(0.045, 0.06, 0.12), vec3f(0.008, 0.014, 0.045), sqrt(up));
  let noon = mix(vec3f(0.68, 0.80, 0.92), vec3f(0.13, 0.32, 0.66), pow(up, 0.55));
  var c = mix(night, noon, day());
  // near the horizon the light of a low sun is orange, and most of it on the sun's side
  let low = exp(-frame.sun * frame.sun / 90.0);
  let toSun = max(dot(way, sunWay()), 0.0);
  c += low * exp(-6.0 * up) * mix(vec3f(0.20, 0.09, 0.10), vec3f(1.0, 0.42, 0.10), pow(toSun, 3.0));
  c += sunLight() * (0.25 * pow(toSun, 24.0) + lamps * 6.0 * smoothstep(0.9993, 0.9997, toSun));
  if (lamps == 0.0) { return c; }
  let toMoon = dot(way, moonWay);
  let dark = 1.0 - day();
  c += dark * vec3f(0.95, 0.93, 0.82) * smoothstep(0.9990, 0.9993, toMoon);
  // stars: one in some of the squares of a net over the sky
  let net = vec2f(atan2(way.x, way.z) * 38.0, way.y * 46.0);
  let at = fract(net) - 0.5;
  let one = floor(net);
  let chance = fract(sin(one.x * 12.99 + one.y * 78.23) * 437.58);
  c += dark * dark * step(0.86, chance) * smoothstep(0.09, 0.02, length(at)) * smoothstep(0.03, 0.2, way.y) * (0.3 + 4.0 * (chance - 0.86));
  return c;
}

// What stands at p, by asking each thing again: the nearest one gives its colour. The fourth number is light of its own.
fn stuff(p: vec3f, n: vec3f) -> vec4f {
  let q = atCabin(p);
  let snow = vec4f(0.86, 0.89, 0.94, 0.0);
  var c = snow;
  var least = min(ground(p), snowman(p, frame.soft));
  let t = trees(p).x;
  if (t < least) { least = t; c = mix(vec4f(0.05, 0.13, 0.09, 0.0), snow, smoothstep(0.35, 0.8, n.y + 0.13 * (sin(9.1 * p.x + 3.7 * p.z + 2.0 * p.y) + sin(6.3 * p.z - 4.9 * p.x + 7.7 * p.y) + sin(12.7 * p.y + 5.3 * p.x - 8.9 * p.z)))); }
  let w = walls(q);
  if (w < least) {
    least = w;
    c = vec4f(vec3f(0.30, 0.17, 0.10) * (0.75 + 0.25 * smoothstep(0.0, 0.25, abs(fract(q.y * 3.2) - 0.5))), 0.0);
    let front = vec2f(abs(abs(q.x) - 1.1), q.y - 1.15);
    if (q.z < -1.5 && max(front.x, abs(front.y)) < 0.38) { c = vec4f(0.5, 0.42, 0.3, 1.0); if (min(front.x, abs(front.y)) < 0.035) { c = vec4f(0.16, 0.09, 0.05, 0.0); } }
    if (q.z < -1.5 && abs(q.x) < 0.38 && q.y < 1.55) { c = vec4f(0.16, 0.09, 0.05, 0.0); }
  }
  let o = roof(q);
  if (o < least) { least = o; c = mix(vec4f(0.24, 0.15, 0.10, 0.0), snow, step(0.3, n.y)); }
  if (nose(p) < least) { least = nose(p); c = vec4f(0.95, 0.36, 0.05, 0.0); }
  if (coal(p) < least) { least = coal(p); c = vec4f(0.02, 0.02, 0.025, 0.0); }
  if (arms(p) < least) { c = vec4f(0.20, 0.11, 0.06, 0.0); }
  return c;
}

// The light that comes from a point p that a ray met, `gone` metres away.
fn lit(p: vec3f, way: vec3f, gone: f32, layer: f32) -> vec3f {
  let n = facing(p, 0.0006 * gone + 0.001);
  if (layer == 3.0) { return 0.5 + 0.5 * n; }
  var c = vec4f(0.8, 0.8, 0.8, 0.0);
  if (layer >= 6.0) { c = stuff(p, n); }
  let bySun = frame.sun > -2.0;
  var lamp = select(moonWay, sunWay(), bySun);
  if (layer < 6.0) { lamp = vec3f(-0.55, 0.55, -0.63); }      // the grey stages have a lamp of their own, behind the eye
  let strong = select(moonLight(), sunLight(), bySun);
  var direct = max(dot(n, lamp), 0.0);
  if (layer >= 5.0 && direct > 0.0) { direct *= shadow(p + 0.02 * n, lamp); }
  if (layer < 6.0) { return vec3f(0.12 + 0.85 * direct); }
  let above = mix(vec3f(0.035, 0.05, 0.10), vec3f(0.20, 0.31, 0.52), day()) * (0.6 + 0.4 * n.y) * openness(p, n);
  var light = strong * direct + above;
  // the windows of the cabin light the snow in front of them
  let q = atCabin(p) - vec3f(0.0, 0.9, -2.3);
  let dark = 1.0 - day();
  light += dark * vec3f(1.0, 0.50, 0.16) * 1.5 / (1.0 + dot(q, q) * 0.9) * step(q.z, 0.75);
  return c.rgb * light + c.a * (0.15 + dark) * vec3f(1.5, 0.85, 0.32);
}

// Far things fade into the colour of the sky behind them.
fn air(c: vec3f, way: vec3f, gone: f32) -> vec3f {
  let left = exp(-pow(gone / 190.0, 1.5));
  return mix(sky(normalize(vec3f(way.x, max(way.y, 0.0) * 0.3 + 0.02, way.z)), 0.0), c, left);
}

fn seen(start: vec3f, way: vec3f) -> vec3f {
  let layer = frame.layer;
  let w = walk(start, way, i32(frame.steps));
  // the lake is flat, so where a ray meets it needs no walk
  let toLake = select(1e9, (water - start.y) / way.y, way.y < 0.0);
  let hit = w.met;
  if (layer == 1.0) { let s = f32(w.steps) / frame.steps; return mix(vec3f(0.03, 0.05, 0.12), mix(vec3f(0.2, 0.45, 0.75), vec3f(1.0, 0.93, 0.75), smoothstep(0.25, 1.0, s)), smoothstep(0.0, 0.35, s)); }
  if (layer == 2.0) { return vec3f(1.0 - smoothstep(0.0, 1.0, pow(min(min(w.gone, toLake), far) / far, 0.45))); }
  if (toLake < w.gone) {
    // a mirror, a little rough: one more walk, from the lake up
    let p = start + toLake * way;
    if (layer == 3.0) { return vec3f(0.5, 1.0, 0.5); }
    if (layer < 6.0) { return vec3f(0.3); }
    let n = normalize(vec3f(0.004 * sin(3.1 * p.x + 2.0 * p.z), 1.0, 0.007 * sin(2.3 * p.z - 0.7 * p.x)));
    let up = reflect(way, n);
    let v = walk(p + vec3f(0.0, 0.02, 0.0), up, 60);
    var c = sky(up, 1.0);
    if (v.met) { let there = p + v.gone * up; c = lit(there, up, v.gone, layer); if (layer >= 7.0) { c = air(c, up, v.gone + toLake); } }
    let share = 0.12 + 0.88 * pow(1.0 - max(-way.y, 0.0), 5.0);
    c = mix(mix(vec3f(0.005, 0.012, 0.025), vec3f(0.03, 0.10, 0.15), day()), c, share);
    if (layer >= 7.0) { c = air(c, way, toLake); }
    return c;
  }
  if (!hit) { if (layer >= 6.0) { return sky(way, 1.0); } return vec3f(select(0.05, 0.5, layer == 3.0)); }
  let c = lit(start + w.gone * way, way, w.gone, layer);
  if (layer >= 7.0) { return air(c, way, w.gone); }
  return c;
}

// The eye stands on a circle around the snowman and looks across it.
fn at(place: vec2f) -> vec3f {
  let x = (2.0 * place.x - frame.size.x) / frame.size.y;
  let y = (frame.size.y - 2.0 * place.y) / frame.size.y;
  let start = vec3f(-8.2 * sin(frame.turn), frame.lift, -8.2 * cos(frame.turn));
  let ahead = normalize(vec3f(0.0, 1.9, 0.0) - start);
  let right = normalize(vec3f(ahead.z, 0.0, -ahead.x));
  let up = cross(ahead, right);
  let way = normalize(1.75 * ahead + x * right + y * up);
  var c = seen(start, way);
  if (frame.layer >= 6.0) { c = c * 1.05 / (1.0 + 0.32 * c); c = pow(c, vec3f(1.0 / 2.2)); }
  return c;
}

@fragment fn pixel(@builtin(position) place: vec4f) -> @location(0) vec4f {
  // the edges are softened: four rays for a pixel, or one
  let more = frame.spare[0].x;
  if (more < 2.0) { return vec4f(at(place.xy), 1.0); }
  let c = at(place.xy + vec2f(-0.125, -0.375)) + at(place.xy + vec2f(0.375, -0.125)) + at(place.xy + vec2f(0.125, 0.375)) + at(place.xy + vec2f(-0.375, 0.125));
  return vec4f(c / 4.0, 1.0);
}

@vertex fn corner(@builtin(vertex_index) i: u32) -> @builtin(position) vec4f {
  return vec4f(f32(i & 1u) * 4.0 - 1.0, f32(i >> 1u) * 4.0 - 1.0, 0.0, 1.0);
}

// The kernel: `look` of deep.nim in float32, for a strip of a picture. Each point is a small distance from a path that was followed with
// many digits, so float32 only ever holds small distances, and never a place on the plane.
struct Job {
  wide: u32, high: u32, from_row: u32, limit: u32,      // the picture, the strip's first row, the turns
  start: u32, last: u32, zero: u32, zero_last: u32,     // where the points begin, and where the path from 0 does
  pixel: f32, julia: f32, unit: f32, unused: f32,       // the width of a pixel; 1 for a Julia set; what the slope is counted in
}
@group(0) @binding(0) var<uniform> job: Job;
@group(0) @binding(1) var<storage, read> path: array<vec2f>;
@group(0) @binding(2) var<storage, read_write> seen: array<vec4f>;          // turns, distance in pixels, which way is uphill
@group(0) @binding(3) var<storage, read_write> late: array<atomic<u32>, 2>; // how many left in the last half of the turns, and in the last three quarters

const far = 65536.0;

fn times(a: vec2f, b: vec2f) -> vec2f { return vec2f(a.x * b.x - a.y * b.y, a.x * b.y + a.y * b.x); }

@compute @workgroup_size(8, 8)
fn item(@builtin(global_invocation_id) id: vec3u) {
  let row = id.y + job.from_row;
  if (id.x >= job.wide || row >= job.high) { return; }
  let from_middle = vec2f(f32(id.x) + 0.5 - 0.5 * f32(job.wide), 0.5 * f32(job.high) - 0.5 - f32(row)) * job.pixel;
  let c = from_middle * (1.0 - job.julia);
  var d = from_middle * job.julia;
  var slope = vec2f(job.unit * job.julia, 0.0);
  let grows = vec2f(job.unit * (1.0 - job.julia), 0.0);
  var m = job.start;
  var last = job.last;
  var z = path[m] + d;
  var answer = vec4f(-1.0, 0.0, 0.0, 0.0);
  for (var n = 1u; n <= job.limit; n++) {
    slope = 2.0 * times(z, slope) + grows;
    d = times(2.0 * path[m] + d, d) + c;
    m++;
    z = path[m] + d;
    let size = dot(z, z);
    if (size > far) {
      let r = sqrt(size);
      let longest = max(max(abs(slope.x), abs(slope.y)), 1e-37);
      let way = slope / longest;                          // so that its square stays within a float32
      let s = length(way);
      let up = vec2f(dot(z, way), z.y * way.x - z.x * way.y) / (r * s);
      answer = vec4f(f32(n) + 1.0 - log2(log(size) / log(far)), 2.0 * r * log(r) / (s * longest) * (job.unit / job.pixel), up);
      if (2u * n > job.limit) { atomicAdd(&late[0], 1u); }
      if (4u * n > job.limit) { atomicAdd(&late[1], 1u); }
      break;
    }
    if (job.julia > 0.5 && abs(slope.x) + abs(slope.y) < 1e-16 * job.unit) { break; }
    if (size < dot(d, d) || m == last) { d = z; m = job.zero; last = job.zero_last; }
  }
  seen[row * job.wide + id.x] = answer;
}

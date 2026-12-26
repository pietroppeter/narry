// The same generation with 32 cells in each number. It is called once for each number.
@group(0) @binding(0) var<uniform> size: vec2u;                     // how many numbers in a row, and how many rows
@group(0) @binding(1) var<storage, read> board: array<u32>;
@group(0) @binding(2) var<storage, read_write> next: array<u32>;

fn cells(x: u32, y: u32) -> u32 { return board[(y % size.y) * size.x + x % size.x]; }

// Each of the 32 cells with its left and right neighbours, counted: x holds the ones, y the twos.
fn three(x: u32, y: u32) -> vec2u {
  let here = cells(x, y);
  let left = (here << 1u) | (cells(x + size.x - 1u, y) >> 31u);
  let right = (here >> 1u) | (cells(x + 1u, y) << 31u);
  return vec2u(left ^ here ^ right, (left & here) | (right & (left ^ here)));
}

@compute @workgroup_size(8, 8) fn item(@builtin(global_invocation_id) at: vec3u) {
  if (at.x >= size.x || at.y >= size.y) { return; }
  let a = three(at.x, at.y + size.y - 1u);
  let b = three(at.x, at.y);
  let c = three(at.x, at.y + 1u);
  let ones = a.x ^ b.x ^ c.x;
  let carry = (a.x & b.x) | (c.x & (a.x ^ b.x));
  let ab = a.y ^ b.y;
  let cd = c.y ^ carry;
  let twos = ab ^ cd;
  let fours = (a.y & b.y) ^ (c.y & carry) ^ (ab & cd);
  let here = cells(at.x, at.y);
  next[at.y * size.x + at.x] = (ones & twos & ~fours) | (here & fours & ~(ones | twos));
}

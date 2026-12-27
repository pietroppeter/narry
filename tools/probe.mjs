import http from 'http';
import zlib from 'zlib';
import { spawn } from 'child_process';
http.createServer((q, a) => a.setHeader('content-type', 'text/html').end('<!doctype html><body>probe</body>')).listen(8124);
const driver = spawn('safaridriver', ['-p', '4545'], { stdio: 'inherit' });
const wait = ms => new Promise(f => setTimeout(f, ms));
await wait(3000);
const call = async (method, where, body) => {
  const answer = await (await fetch('http://localhost:4545' + where, { method, body: body && JSON.stringify(body) })).json();
  if (answer.value && answer.value.error) throw new Error(answer.value.message);
  return answer.value;
};
const session = await call('POST', '/session', { capabilities: { alwaysMatch: { browserName: 'safari' } } });
const here = '/session/' + session.sessionId;
const page = script => call('POST', here + '/execute/sync', { script, args: [] });
function distinct(png) {
  const wide = png.readUInt32BE(16), high = png.readUInt32BE(20), each = (png[24] / 8) * (png[25] === 6 ? 4 : 3), data = [];
  for (let at = 8; at < png.length; at += 12 + png.readUInt32BE(at)) if (png.toString('latin1', at + 4, at + 8) === 'IDAT') data.push(png.subarray(at + 8, at + 8 + png.readUInt32BE(at)));
  const raw = zlib.inflateSync(Buffer.concat(data)), line = wide * each, seen = new Set();
  let above = Buffer.alloc(line);
  for (let y = 0; y < high; y++) {
    const filter = raw[y * (line + 1)], row = Buffer.from(raw.subarray(y * (line + 1) + 1, (y + 1) * (line + 1)));
    for (let i = 0; i < line; i++) {
      const a = i < each ? 0 : row[i - each], b = above[i], c = i < each ? 0 : above[i - each], p = a + b - c;
      const nearest = Math.abs(p - a) <= Math.abs(p - b) && Math.abs(p - a) <= Math.abs(p - c) ? a : Math.abs(p - b) <= Math.abs(p - c) ? b : c;
      row[i] += [0, a, b, (a + b) >> 1, nearest][filter];
    }
    for (let i = 0; i < line; i += each) seen.add(row.toString('hex', i, i + each));
    above = row;
  }
  return seen.size;
}
await call('POST', here + '/url', { url: 'http://localhost:8124/' });
console.log('pixels of the screen', await page('return devicePixelRatio + " " + navigator.userAgent'));
for (const often of [false, true]) for (const oftenSmall of [false, true]) for (const side of [200, 720, 1440]) for (const way of ['fill', 'draw']) {
  await page(`document.body.replaceChildren(); const c = document.createElement('canvas'); c.style.width = '300px'; c.width = c.height = ${side}; document.body.append(c);
    const pen = c.getContext('2d', { willReadFrequently: ${often} });
    if ('${way}' === 'fill') for (let k = 0; k < 10; k++) { pen.fillStyle = 'rgb(' + 25 * k + ' 0 200)'; pen.fillRect(k * c.width / 10, 0, c.width / 10, c.height); }
    else { const s = document.createElement('canvas'); s.width = s.height = 10; const d = new ImageData(10, 10); for (let k = 0; k < 100; k++) d.data.set([k * 2, 0, 200, 255], 4 * k);
      s.getContext('2d', { willReadFrequently: ${oftenSmall} }).putImageData(d, 0, 0); pen.imageSmoothingEnabled = false; pen.drawImage(s, 0, 0, c.width, c.height); }`);
  await wait(400);
  const read = await page(`try { return new Set(new Uint32Array(document.querySelector('canvas').getContext('2d').getImageData(0, 0, ${side}, ${side}).data.buffer)).size } catch (e) { return String(e) }`);
  const element = await page('return document.querySelector("canvas")');
  const seen = distinct(Buffer.from(await call('GET', here + '/element/' + Object.values(element)[0] + '/screenshot'), 'base64'));
  console.log('PROBE often', often, 'small often', oftenSmall, side, way, '| read', read, '| seen', seen);
}
await call('DELETE', here); driver.kill(); process.exit(0);

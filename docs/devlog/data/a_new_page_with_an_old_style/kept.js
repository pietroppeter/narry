// Does a mark in the address stop a browser from using a style file it has kept? A small server gives every file ten minutes (max-age=600), as GitHub Pages
// does. Chromium opens page one, the site is "updated", and it opens page two, first with one address for the style file, then with a mark that changes.
// It writes what each page asked the server for. node kept.js
const http=require('http');const {chromium}=require('playwright');(async()=>{const b=await chromium.launch();
for(const marked of [false,true]){let version='old',asked=[];
const server=http.createServer((q,r)=>{asked.push(q.url);const css=q.url.startsWith('/site.css');
r.writeHead(200,{'cache-control':'max-age=600','content-type':css?'text/css':'text/html'});
r.end(css?`body{--style:${version}}`:`<link rel="icon" href="data:,"><link rel="stylesheet" href="/site.css${marked?'?v='+version:''}"><p>the ${version} page`)});
await new Promise(done=>server.listen(0,done));const site=`http://localhost:${server.address().port}`;
const p=await (await b.newContext()).newPage();console.log(marked?'with a mark:':'one address:');
for(const page of ['/one/','/two/']){asked=[];await p.goto(site+page,{waitUntil:'load'});
const style=await p.evaluate(()=>getComputedStyle(document.body).getPropertyValue('--style').trim());
console.log(`  ${await p.textContent('p')} got the ${style} style; asked for\n    ${asked.join(' and ')}`);version='new'}
server.close()}await b.close()})()

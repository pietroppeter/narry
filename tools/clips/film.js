// Films a figure of a built page of the site for the home page: it presses the figure's own buttons, moves the page's clock one
// frame at a time, and saves a JPEG for each frame.
//   node film.js NAME FOLDER     FOLDER/NAME/0000.jpg and on; films.sh runs them all
const {chromium}=require('playwright'),fs=require('fs');
const path=require('path'),site=(process.env.SITE||path.join(__dirname,'../../docs/devlog'))+'/';
const plans={
 town:{u:'a-town-of-arrays',a:'town',n:180,turn:true,start:async(p,f)=>{await f.evaluate(e=>{const s=e.querySelector('input');s.value=14;s.dispatchEvent(new Event('input',{bubbles:true}));const c=e.querySelector('canvas');c.setPointerCapture=()=>{};window.finger=(k,x)=>c.dispatchEvent(new PointerEvent(k,{clientX:x,pointerId:1,bubbles:true}));finger('pointerdown',0)})}},
 life:{u:'game-of-life-on-an-array',a:'life',n:150,step:170,svg:true,start:async(p,f)=>{await f.locator('button',{hasText:/^play$/}).click()}},
 roots:{u:'roots-that-fly',a:'roots',n:144,svg:true,start:async(p,f)=>{await f.locator('button',{hasText:'fly'}).click()}}};
(async()=>{const k=process.argv[2],q=plans[k],folder=path.join(process.argv[3],k);const b=await chromium.launch();const p=await b.newPage({viewport:{width:480,height:900},colorScheme:'light',deviceScaleFactor:1.5});
p.on('pageerror',e=>console.log(k,'ERR',e.message.slice(0,150)));await p.clock.install();const tick=ms=>p.clock.runFor(ms);
await p.goto('file://'+site+q.u+'/index.html');await tick(600);const f=p.locator(`[data-app="${q.a}"]`).first();await f.scrollIntoViewIfNeeded();await p.waitForTimeout(300);await tick(200);
if(q.start)await q.start(p,f);fs.mkdirSync(folder,{recursive:true});const bx=await f.locator('svg').count()?await f.locator('svg').first().boundingBox():null;const t=Date.now();
for(let i=0;i<q.n;i++){await tick(q.step||42);
 const out=path.join(folder,String(i).padStart(4,'0')+'.jpg');
 // a finger that goes across the whole canvas turns the town by 3.6 radians (app.nim of the post): 75 degrees to each side, never the back
 if(q.turn){await f.locator('canvas').first().evaluate((c,angle)=>finger('pointermove',angle/3.6*c.clientWidth),1.3*Math.sin(2*Math.PI*i/q.n));await tick(42)}
 if(q.svg){await p.screenshot({path:out,type:'jpeg',quality:92,clip:bx})}
 else{const d=await f.locator('canvas').first().evaluate(c=>{const o=document.createElement('canvas');const s=Math.min(720/c.width,1);o.width=c.width*s;o.height=c.height*s;const g=o.getContext('2d');g.fillStyle='#fbfbf9';g.fillRect(0,0,o.width,o.height);g.drawImage(c,0,0,o.width,o.height);return o.toDataURL('image/jpeg',.92)});fs.writeFileSync(out,Buffer.from(d.split(',')[1],'base64'))}
 if(Date.now()-t>100000){console.log(k,'stopped at',i);break}}
console.log(k,'done',Date.now()-t);await b.close()})()

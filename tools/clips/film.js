// Films a figure of a built page of the site for the home page: it presses the figure's own buttons, moves the page's clock one
// frame at a time, and saves a JPEG for each frame. The crystal grows in real time, because it measures how long its work takes.
//   node film.js NAME FOLDER     FOLDER/NAME/0000.jpg and on; films.sh runs them all
const {chromium}=require('playwright'),fs=require('fs');
const path=require('path'),site=(process.env.SITE||path.join(__dirname,'../../docs/devlog'))+'/';
const plans={globe:{u:'what-happens-in-a-snow-globe',a:'globe',n:168,start:async(p,f)=>{await f.locator('button',{hasText:'Shake it'}).click()},at:{60:'Twist it'}},
 grow:{u:'how-snow-crystals-grow',a:'grow',n:170,real:true,start:async(p,f)=>{await f.locator('button').nth(1).click();await f.locator('button').nth(0).click()}},
 town:{u:'a-town-of-arrays',a:'town',n:144,drag:true},
 life:{u:'game-of-life-on-an-array',a:'life',n:150,step:170,svg:true,start:async(p,f)=>{await f.locator('button',{hasText:/^play$/}).click()}},
 drums:{u:'two-drums-that-sound-the-same',a:'drums',n:120,svg:true,step:50,start:async(p,f)=>{await f.locator('button',{hasText:'hit A'}).click()},at:{62:'hit B'}},
 roots:{u:'roots-that-fly',a:'roots',n:144,svg:true,start:async(p,f)=>{await f.locator('button',{hasText:'fly'}).click()}}};
(async()=>{const k=process.argv[2],q=plans[k],folder=path.join(process.argv[3],k);const b=await chromium.launch();const p=await b.newPage({viewport:{width:480,height:900},colorScheme:'light',deviceScaleFactor:1.5});
p.on('pageerror',e=>console.log(k,'ERR',e.message.slice(0,150)));if(!q.real)await p.clock.install();const tick=ms=>q.real?p.waitForTimeout(ms):p.clock.runFor(ms);
await p.goto('file://'+site+q.u+'/index.html');await tick(600);const f=p.locator(`[data-app="${q.a}"]`).first();await f.scrollIntoViewIfNeeded();await p.waitForTimeout(300);await tick(200);
if(q.start)await q.start(p,f);fs.mkdirSync(folder,{recursive:true});const bx=await f.locator('svg').count()?await f.locator('svg').first().boundingBox():null;const t=Date.now();
for(let i=0;i<q.n;i++){await tick(q.step||42);if(q.at&&q.at[i])await f.locator('button',{hasText:q.at[i]}).click();
 const out=path.join(folder,String(i).padStart(4,'0')+'.jpg');
 if(q.drag){await p.evaluate(([a,i,n])=>{const s=document.querySelectorAll(`[data-app="${a}"] input`)[0];s.value=+s.min+(s.max-s.min)*(0.05+0.4*i/n);s.dispatchEvent(new Event('input',{bubbles:true}))},[q.a,i,q.n]);}
 if(q.svg){await p.screenshot({path:out,type:'jpeg',quality:92,clip:bx})}
 else{const d=await f.locator('canvas').first().evaluate(c=>{const o=document.createElement('canvas');const s=Math.min(720/c.width,1);o.width=c.width*s;o.height=c.height*s;const g=o.getContext('2d');g.fillStyle='#fbfbf9';g.fillRect(0,0,o.width,o.height);g.drawImage(c,0,0,o.width,o.height);return o.toDataURL('image/jpeg',.92)});fs.writeFileSync(out,Buffer.from(d.split(',')[1],'base64'))}
 if(Date.now()-t>100000){console.log(k,'stopped at',i);break}}
console.log(k,'done',Date.now()-t);await b.close()})()

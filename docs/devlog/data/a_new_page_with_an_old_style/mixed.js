// Makes matching.png and mixed.png: narry's home page of 31 December 2026, opened in Chromium at a phone's size, first as it is and then with the
// site.css of commit ea10eaa, the last one before Bubble Star. OLD_CSS is that file. node mixed.js OLD_CSS FOLDER
const {chromium}=require('playwright');const fs=require('fs');(async()=>{const b=await chromium.launch();
for(const [n,old] of [['matching',false],['mixed',true]]){const p=await b.newPage({viewport:{width:390,height:700},deviceScaleFactor:2});
if(old)await p.route('**/assets/site.css*',r=>r.fulfill({contentType:'text/css',body:fs.readFileSync(process.argv[2],'utf8')}));
await p.goto('https://pietroppeter.github.io/narry/',{waitUntil:'load'});await p.waitForTimeout(800);
await p.screenshot({path:`${process.argv[3]}/${n}.png`,clip:{x:0,y:0,width:390,height:60}})}await b.close()})()

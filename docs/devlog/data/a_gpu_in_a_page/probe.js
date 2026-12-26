(async()=>{ const a=navigator.gpu&&await navigator.gpu.requestAdapter(); console.log('adapter', !!navigator.gpu, !!a, a&&a.info&&a.info.architecture); if(!a){console.log('over');return}
 const d=await a.requestDevice();
 const run=async(body)=>{ const code=`@group(0) @binding(0) var<storage,read_write> z: array<f32>; @group(0) @binding(1) var<storage,read> t: array<f32>;
 fn kept(x: f32) -> f32 { return bitcast<f32>(bitcast<u32>(x) ^ bitcast<u32>(t[1])); }
 fn poly(r: f32) -> f32 { return r + r * r * (0.5 + r * (0.166665183 + r * (0.0416662042 + r * (0.00836895371 + r * 0.00139506003)))); }
 @compute @workgroup_size(1) fn main(){ let x=t[0]; ${body} }`;
 const z=d.createBuffer({size:64,usage:0x84}), t=d.createBuffer({size:16,usage:0x88}); d.queue.writeBuffer(t,0,new Float32Array([88.72259521484375,0,0,0]));
 const p=await d.createComputePipelineAsync({layout:'auto',compute:{module:d.createShaderModule({code}),entryPoint:'main'}});
 const e=d.createCommandEncoder(),s=e.beginComputePass(); s.setPipeline(p); s.setBindGroup(0,d.createBindGroup({layout:p.getBindGroupLayout(0),entries:[{binding:0,resource:{buffer:z}},{binding:1,resource:{buffer:t}}]})); s.dispatchWorkgroups(1); s.end();
 const b=d.createBuffer({size:64,usage:9}); e.copyBufferToBuffer(z,0,b,0,64); d.queue.submit([e.finish()]); await b.mapAsync(1); return [...new Float32Array(b.getMappedRange().slice(0))].slice(0,8); };
 const tries={
  asitis:'let k=floor(x*1.44269504+0.5); let r=(x-k*0.693145752)-k*1.42860677e-6; z[0]=1.0+poly(r); z[1]=0.0; ',
  parts:'let k=floor(x*1.44269504+0.5); let r=(x-k*0.693145752)-k*1.42860677e-6; z[0]=1.0+poly(r); z[1]=k; z[2]=x-k*0.693145752; z[3]=k*1.42860677e-6; z[4]=r; z[5]=poly(r);',
  kept1:'let k=floor(x*1.44269504+0.5); let h=kept(x-k*0.693145752); let r=h-k*1.42860677e-6; z[0]=1.0+poly(r);',
  kept2:'let k=kept(floor(x*1.44269504+0.5)); let r=(x-k*0.693145752)-k*1.42860677e-6; z[0]=1.0+poly(r);',
  kept3:'let k=kept(floor(x*1.44269504+0.5)); let h=kept(x-k*0.693145752); let r=kept(h-k*1.42860677e-6); z[0]=1.0+kept(poly(r));',
  fma:'let k=floor(x*1.44269504+0.5); let r=fma(k,-1.42860677e-6,fma(k,-0.693145752,x)); z[0]=1.0+poly(r);' };
 const x=88.72259521484375, want=Math.exp(x-128*Math.LN2);
 for (const n in tries) { const g=await run(tries[n]); console.log(n, ((g[0]-want)/2**-24).toFixed(3), g.join(' ')); }
 console.log('over'); })()

---
source_file: "docs/interactives/w05-plate-3d.html"
type: "document"
community: "Explainer Pages"
tags:
  - graphify/document
  - graphify/EXTRACTED
  - community/Explainer_Pages
---

# interactives/w05-plate-3d.html

<!-- context:start (graphify-out/enrich_vault.py: run it again after an export) -->
## Context

File [docs/interactives/w05-plate-3d.html](vscode://file/C:/Users/3agamawy/fieldgeom/docs/interactives/w05-plate-3d.html) · 137 lines

Recent commits:

- 2026-12-04 · `b0815fe8` · docs: interactive explainers in the README

> [!abstract]- Full source (137 lines)
> ```html
> <!DOCTYPE html><html lang="en"><head><meta charset="utf-8"><meta name="viewport" content="width=device-width,initial-scale=1"><title>Plate with a hole, 3D</title><script src="shim.js"></script></head><body>
> <style>
> .wrap{display:flex;flex-wrap:wrap;gap:16px;padding:.5rem 0}
> .pane{flex:1 1 300px;border:0.5px solid var(--border);border-radius:12px;padding:12px;min-width:0}
> .pane h3{margin:0 0 2px;font-size:16px}
> .sub{font-size:13px;color:var(--text-secondary);margin:0 0 8px}
> .pane canvas{width:100%;height:270px;display:block;cursor:grab;touch-action:none}
> .read{font-size:13px;color:var(--text-secondary);line-height:1.6;margin-top:6px;min-height:42px}
> .read b{font-weight:500;color:var(--text-primary)}
> .ctl{display:flex;align-items:center;gap:10px;font-size:13px;color:var(--text-secondary);margin:6px 0}
> .ctl input{flex:1}
> .flash{animation:fl .6s}
> @keyframes fl{0%{background:var(--bg-warning)}100%{background:transparent}}
> .sr-only{position:absolute;width:1px;height:1px;overflow:hidden;clip:rect(0 0 0 0)}
> </style>
> <h2 class="sr-only">3D comparison of a plate with a hole as a B-rep with faces, edges and changing topology, and as a signed distance field shown as nested see-through offset shells with a 3D probe sphere that touches the part at its closest point.</h2>
> <div class="wrap">
> <div class="pane"><h3>B-rep (Parasolid, Open CASCADE)</h3><p class="sub">Faces and edges stitched into a graph</p><canvas id="cb"></canvas><div class="read" id="bread"></div></div>
> <div class="pane"><h3>Field (fieldgeom)</h3><p class="sub">One function filling all of 3D space</p><canvas id="cf"></canvas><div class="read" id="fread"></div></div>
> </div>
> <div class="ctl"><span style="min-width:110px">Hole position</span><input type="range" id="cx" min="-0.6" max="2.2" step="0.01" value="0.4"></div>
> <div class="ctl"><span style="min-width:110px">Hole radius</span><input type="range" id="r" min="0.2" max="0.7" step="0.01" value="0.45"></div>
> <div class="ctl"><span style="min-width:110px">Probe distance</span><input type="range" id="pl" min="0.05" max="0.8" step="0.01" value="0.3"></div>
> <div style="display:flex;gap:16px;flex-wrap:wrap;font-size:12px;color:var(--text-secondary);margin-top:6px">
> <span><span style="display:inline-block;width:12px;height:12px;background:#AFA9EC;vertical-align:middle;border-radius:2px"></span> plane face</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#F0997B;vertical-align:middle;border-radius:2px"></span> cylinder face</span>
> <span><span style="display:inline-block;width:14px;height:3px;background:var(--text-primary);vertical-align:middle"></span> edge</span>
> <span><span style="display:inline-block;width:12px;height:12px;background:#9FE1CB;opacity:.8;vertical-align:middle;border-radius:2px"></span> shells at d = 0.12, 0.24, 0.36</span>
> <span><span style="display:inline-block;width:12px;height:12px;border-radius:50%;background:#FAC775;vertical-align:middle"></span> probe sphere, empty of surface</span>
> <span><span style="display:inline-block;width:8px;height:8px;border-radius:50%;background:#EF9F27;vertical-align:middle"></span> closest point</span>
> </div>
> <script>
> const FS=`precision highp float;
> uniform vec2 uRes;uniform float uYaw,uPitch,uCx,uR,uDark,uMode,uProbeOn,uPr;uniform vec3 uP,uQ;
> const vec3 B=vec3(1.6,0.25,1.0);
> float sdBox(vec3 p){vec3 q=abs(p)-B;return length(max(q,0.))+min(max(q.x,max(q.y,q.z)),0.);}
> float mapP(vec3 p){return max(sdBox(p),uR-length(p.xz-vec2(uCx,0.)));}
> vec3 nrm(vec3 p){vec2 e=vec2(.001,0.);return normalize(vec3(mapP(p+e.xyy)-mapP(p-e.xyy),mapP(p+e.yxy)-mapP(p-e.yxy),mapP(p+e.yyx)-mapP(p-e.yyx)));}
> float sph(vec3 ro,vec3 rd,vec3 c,float r){vec3 oc=ro-c;float b=dot(oc,rd);float h=b*b-dot(oc,oc)+r*r;if(h<0.)return -1.;return -b-sqrt(h);}
> void add(inout vec4 a,vec3 c,float al){a.rgb+=(1.-a.a)*c*al;a.a+=(1.-a.a)*al;}
> vec3 L=normalize(vec3(.5,.9,.4));
> void shell(inout vec4 acc,vec3 p,vec3 rd,float dp,float d,float lv,float k){
>  if((dp-lv)*(d-lv)<0.){vec3 n=nrm(p);float fr=pow(1.-abs(dot(n,rd)),2.);
>   vec3 c=uDark>.5?mix(vec3(.36,.79,.65),vec3(.62,.88,.78),k):mix(vec3(.06,.55,.4),vec3(.45,.8,.68),k);
>   add(acc,c*(.75+.25*max(dot(n,L),0.)),.07+.32*fr);}}
> void main(){
> vec2 uv=(gl_FragCoord.xy-.5*uRes)/uRes.y;
> vec3 ro=5.4*vec3(cos(uPitch)*sin(uYaw),sin(uPitch),cos(uPitch)*cos(uYaw));
> vec3 f=normalize(-ro),r=normalize(cross(f,vec3(0.,1.,0.))),u=cross(r,f);
> vec3 rd=normalize(f*1.9+uv.x*r+uv.y*u);
> vec4 acc=vec4(0.);
> if(uMode<.5){
>  float t=0.,ts=-1.;
>  for(int i=0;i<120;i++){vec3 p=ro+rd*t;float d=mapP(p);if(d<.0006*t){ts=t;break;}t+=d;if(t>12.)break;}
>  if(ts>0.){vec3 p=ro+rd*ts;vec3 n=nrm(p);float dif=.55+.45*max(dot(n,L),0.);
>   float d0=abs(p.x-B.x),d1=abs(p.x+B.x),d2=abs(p.y-B.y),d3=abs(p.y+B.y),d4=abs(p.z-B.z),d5=abs(p.z+B.z),d6=abs(length(p.xz-vec2(uCx,0.))-uR);
>   float w=.0032*ts,w2=.009*ts;
>   float c1=step(d0,w)+step(d1,w)+step(d2,w)+step(d3,w)+step(d4,w)+step(d5,w)+step(d6,w);
>   float c2=step(d0,w2)+step(d1,w2)+step(d2,w2)+step(d3,w2)+step(d4,w2)+step(d5,w2)+step(d6,w2);
>   bool cyl=d6<min(min(min(d0,d1),min(d2,d3)),min(d4,d5));
>   vec3 base=cyl?(uDark>.5?vec3(.6,.24,.11):vec3(.94,.6,.48)):(uDark>.5?vec3(.33,.29,.6):vec3(.69,.66,.93));
>   vec3 c=base*dif;if(c1>=2.||c2>=3.)c=uDark>.5?vec3(.95):vec3(.12);
>   acc=vec4(c,1.);}
> }else{
>  float tOp=1e9;vec3 opC=vec3(0.);
>  if(uProbeOn>.5){float a1=sph(ro,rd,uP,.04);if(a1>0.){tOp=a1;opC=uDark>.5?vec3(1.):vec3(.08);}
>   float a2=sph(ro,rd,uQ,.045);if(a2>0.&&a2<tOp){tOp=a2;opC=vec3(.94,.62,.15);}}
>  float tS=uProbeOn>.5?sph(ro,rd,uP,uPr):-1.;bool sDone=tS<0.;bool hit=false;
>  float t=0.,dp=mapP(ro);
>  for(int i=0;i<260;i++){
>   if(acc.a>.97||t>tOp)break;
>   vec3 p=ro+rd*t;float d=mapP(p);
>   if(!sDone&&t>=tS){vec3 sp=ro+rd*tS;vec3 n=normalize(sp-uP);float fr=pow(1.-abs(dot(n,rd)),2.);add(acc,vec3(.98,.78,.46)*(.8+.2*max(dot(n,L),0.)),.12+.3*fr);sDone=true;}
>   if(d<.0006*t){vec3 n=nrm(p);float dif=.55+.45*max(dot(n,L),0.);vec3 base=uDark>.5?vec3(.45,.45,.43):vec3(.74,.74,.71);add(acc,base*dif,1.);hit=true;break;}
>   shell(acc,p,rd,dp,d,.12,0.);shell(acc,p,rd,dp,d,.24,.5);shell(acc,p,rd,dp,d,.36,1.);
>   float s=min(min(d,abs(d-.12)),min(abs(d-.24),abs(d-.36)));
>   s=max(s,.002+.0012*t);dp=d;t+=s;if(t>12.)break;}
>  if(!hit&&tOp<1e8)add(acc,opC,1.);
> }
> gl_FragColor=acc;}`;
> const VS=`attribute vec2 p;void main(){gl_Position=vec4(p,0.,1.);}`;
> const dark=(document.documentElement.dataset.mode||(matchMedia('(prefers-color-scheme: dark)').matches?'dark':'light'))==='dark';
> const S={yaw:0.65,pitch:0.55,cx:0.4,r:0.45,pl:0.3,probe:null};
> function mk(cv,mode){const gl=cv.getContext('webgl',{premultipliedAlpha:true,antialias:true});if(!gl)return null;
>  const sh=(t,s)=>{const o=gl.createShader(t);gl.shaderSource(o,s);gl.compileShader(o);return o;};
>  const pr=gl.createProgram();gl.attachShader(pr,sh(gl.VERTEX_SHADER,VS));gl.attachShader(pr,sh(gl.FRAGMENT_SHADER,FS));gl.linkProgram(pr);gl.useProgram(pr);
>  const b=gl.createBuffer();gl.bindBuffer(gl.ARRAY_BUFFER,b);gl.bufferData(gl.ARRAY_BUFFER,new Float32Array([-1,-1,3,-1,-1,3]),gl.STATIC_DRAW);
>  const l=gl.getAttribLocation(pr,'p');gl.enableVertexAttribArray(l);gl.vertexAttribPointer(l,2,gl.FLOAT,false,0,0);
>  const U=n=>gl.getUniformLocation(pr,n);
>  const u={res:U('uRes'),yaw:U('uYaw'),pitch:U('uPitch'),cx:U('uCx'),r:U('uR'),dk:U('uDark'),md:U('uMode'),po:U('uProbeOn'),pr:U('uPr'),p:U('uP'),q:U('uQ')};
>  return function(){const dpr=Math.min(window.devicePixelRatio||1,2),W=cv.clientWidth,H=cv.clientHeight;if(cv.width!==Math.round(W*dpr)||cv.height!==Math.round(H*dpr)){cv.width=Math.round(W*dpr);cv.height=Math.round(H*dpr);}
>   gl.viewport(0,0,cv.width,cv.height);gl.clearColor(0,0,0,0);gl.clear(gl.COLOR_BUFFER_BIT);
>   gl.uniform2f(u.res,cv.width,cv.height);gl.uniform1f(u.yaw,S.yaw);gl.uniform1f(u.pitch,S.pitch);gl.uniform1f(u.cx,S.cx);gl.uniform1f(u.r,S.r);gl.uniform1f(u.dk,dark?1:0);gl.uniform1f(u.md,mode);
>   const P=S.probe;gl.uniform1f(u.po,P?1:0);gl.uniform1f(u.pr,P?Math.abs(P.d):0);gl.uniform3f(u.p,P?P.p[0]:0,P?P.p[1]:0,P?P.p[2]:0);gl.uniform3f(u.q,P?P.q[0]:0,P?P.q[1]:0,P?P.q[2]:0);
>   gl.drawArrays(gl.TRIANGLES,0,3);};}
> const cb=document.getElementById('cb'),cf=document.getElementById('cf');
> const rb=mk(cb,0),rf=mk(cf,1);
> function sdBox(x,y,z){const qx=Math.abs(x)-1.6,qy=Math.abs(y)-.25,qz=Math.abs(z)-1;return Math.hypot(Math.max(qx,0),Math.max(qy,0),Math.max(qz,0))+Math.min(Math.max(qx,qy,qz),0);}
> function sdfW(x,y,z){const b=sdBox(x,y,z),h=S.r-Math.hypot(x-S.cx,z);return {d:Math.max(b,h),win:b>=h?'plate box':'hole cylinder'};}
> const sdf=(x,y,z)=>sdfW(x,y,z).d;
> let lastTopo='',lastRay=null;
> function readB(){const X1=1.6;let topo,txt;
>  if(S.cx+S.r<X1){topo='7 faces · 14 edges';txt='Hole inside: top and bottom faces each gain an inner loop (a circle edge).';}
>  else if(S.cx-S.r>=X1){topo='6 faces · 12 edges';txt='Hole misses the plate: plain box.';}
>  else{topo='8 faces · 18 edges';txt='Hole breaks through: the right face splits in two, circles become arcs, 2 new vertical edges.';}
>  const el=document.getElementById('bread');el.innerHTML=`<b>${topo}</b><br>${txt}`;
>  if(lastTopo&&lastTopo!==topo){el.classList.remove('flash');void el.offsetWidth;el.classList.add('flash');}lastTopo=topo;}
> function readF(){const el=document.getElementById('fread');
>  if(S.probe){const p=S.probe;el.innerHTML=`<b>Probe: d = ${p.d.toFixed(3)}, closest point on the ${p.win}</b><br>The sphere of radius d around the probe contains no surface and touches the part exactly at the orange point.`;}
>  else el.innerHTML=`<b>f = max( box, &minus;cylinder )</b><br>Each shell is every point at one distance. Moving the hole changes one number. Hover near the part to drop a probe.`;}
> function probeFrom(rr){if(!rr){S.probe=null;return;}const {ro,rd}=rr;let t=0,hit=false;
>  for(let i=0;i<200;i++){const p=[ro[0]+rd[0]*t,ro[1]+rd[1]*t,ro[2]+rd[2]*t];const g=sdf(...p)-S.pl;if(g<1e-4){hit=true;break;}t+=g;if(t>12)break;}
>  if(!hit){S.probe=null;return;}
>  const p=[ro[0]+rd[0]*t,ro[1]+rd[1]*t,ro[2]+rd[2]*t],e=1e-4;
>  const gx=sdf(p[0]+e,p[1],p[2])-sdf(p[0]-e,p[1],p[2]),gy=sdf(p[0],p[1]+e,p[2])-sdf(p[0],p[1]-e,p[2]),gz=sdf(p[0],p[1],p[2]+e)-sdf(p[0],p[1],p[2]-e);
>  const gl=Math.hypot(gx,gy,gz)||1,w=sdfW(...p);
>  S.probe={p,d:w.d,win:w.win,q:[p[0]-gx/gl*w.d,p[1]-gy/gl*w.d,p[2]-gz/gl*w.d]};}
> function all(){if(lastRay)probeFrom(ray(cf,lastRay));rb&&rb();rf&&rf();readB();readF();}
> function ray(cv,e){const b=cv.getBoundingClientRect(),W=b.width,H=b.height,ux=(e.clientX-b.left-W/2)/H,uy=(H/2-(e.clientY-b.top))/H;
>  const cp=Math.cos(S.pitch),ro=[5.4*cp*Math.sin(S.yaw),5.4*Math.sin(S.pitch),5.4*cp*Math.cos(S.yaw)];
>  const n=v=>{const l=Math.hypot(...v);return v.map(a=>a/l);},cr=(a,c)=>[a[1]*c[2]-a[2]*c[1],a[2]*c[0]-a[0]*c[2],a[0]*c[1]-a[1]*c[0]];
>  const f=n(ro.map(a=>-a)),r=n(cr(f,[0,1,0])),u=cr(r,f);const rd=n([0,1,2].map(i=>f[i]*1.9+ux*r[i]+uy*u[i]));return {ro,rd};}
> let drag=null;
> [cb,cf].forEach(cv=>{
>  cv.addEventListener('pointerdown',e=>{drag={x:e.clientX,y:e.clientY};cv.setPointerCapture(e.pointerId);cv.style.cursor='grabbing';});
>  cv.addEventListener('pointerup',()=>{drag=null;cv.style.cursor='grab';});
>  cv.addEventListener('pointermove',e=>{
>   if(drag){S.yaw-=(e.clientX-drag.x)*.008;S.pitch=Math.max(-1.2,Math.min(1.45,S.pitch+(e.clientY-drag.y)*.008));drag={x:e.clientX,y:e.clientY};all();return;}
>   if(cv===cf){lastRay={clientX:e.clientX,clientY:e.clientY};probeFrom(ray(cf,lastRay));rf&&rf();readF();}});
>  cv.addEventListener('pointerleave',()=>{if(cv===cf&&!drag){lastRay=null;S.probe=null;rf&&rf();readF();}});});
> const upd=()=>{S.cx=+document.getElementById('cx').value;S.r=+document.getElementById('r').value;S.pl=+document.getElementById('pl').value;all();};
> ['cx','r','pl'].forEach(id=>document.getElementById(id).addEventListener('input',upd));
> window.addEventListener('resize',all);
> if(!rb||!rf){document.getElementById('bread').textContent='WebGL is not available in this view.';}
> all();
> </script>
> </body></html>
> ```

Groups it belongs to:

- Part one tells B-rep versus field with one plate with a hole: the two stacks, 2D, the face set, the box hierarchy, 3D: with [[interactivesw01-stack.html]], [[interactivesw02-plate-2d.html]], [[interactivesw03-face-set.html]], [[interactivesw04-bvh.html]]
<!-- context:end -->

## Connections
- [[A 3D probe sphere of radius d touches the part exactly at the closest point]] - `references` [EXTRACTED]
- [[B-rep in 3D 6 faces and 12 edges, 7 and 14 with the hole inside, 8 and 18 when it breaks through]] - `references` [EXTRACTED]
- [[Eleven explainer pages, one line each on what it shows]] - `references` [EXTRACTED]
- [[Field in 3D see-through shells at d = 0.12, 0.24 and 0.36, ray-marched in WebGL]] - `references` [EXTRACTED]
- [[Part one B-rep versus field (w01 to w05)]] - `references` [EXTRACTED]
- [[Why fields, and why on the GPU seven interactives (modelled, not measured)]] - `references` [EXTRACTED]
- [[imgplate-3d.png]] - `references` [EXTRACTED]
- [[shim.js]] - `references` [EXTRACTED]

#graphify/document #graphify/EXTRACTED #community/Explainer_Pages
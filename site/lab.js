/* The browser displays frames produced by the local C/World process. */
(() => {
const node=id=>document.getElementById(id), button=node('start-run');
const color=name=>getComputedStyle(document.documentElement).getPropertyValue('--loop-'+name).trim();
// The course launcher serves its API over HTTP on one of these two hosts.
if (!button || location.protocol !== 'http:' || !['127.0.0.1', 'localhost'].includes(location.hostname)) return;
let token='',running=false;
const message=text=>node('live-status').textContent=text;
function draw(metadata,frame){
 const canvas=node('live-board'),ctx=canvas.getContext('2d'),rows=metadata.map||metadata.rows;
 if(!Array.isArray(rows)||!rows.length)return;
 const size=Math.min(46,660/rows[0].length);canvas.width=rows[0].length*size;canvas.height=rows.length*size;
 rows.forEach((row,y)=>Array.from(row).forEach((cell,x)=>{ctx.fillStyle=cell==='#'?color('slate'):cell==='C'?color('teal-tint'):'#FFFFFF';ctx.fillRect(x*size+1,y*size+1,size-2,size-2);if('.#'.includes(cell))return;ctx.fillStyle=color('slate');ctx.font='12px sans-serif';ctx.fillText(cell,x*size+size*.35,y*size+size*.6);}));
 const after=frame?.after,robots=Array.isArray(after)?after:after?[after]:metadata.initial_robots||[metadata.initial||metadata.robot].filter(Boolean);
 for(const [x,y] of (frame?.walkers_after||frame?.walkers||metadata.initial_walkers||[])){ctx.beginPath();ctx.fillStyle=color('amber');ctx.arc((x+.5)*size,(y+.5)*size,size*.25,0,2*Math.PI);ctx.fill();}
 for(const [i,r] of robots.entries()){if(!r)continue;ctx.beginPath();ctx.fillStyle=color('teal');ctx.arc((r.x+.5)*size,(r.y+.5)*size,size*.33,0,2*Math.PI);ctx.fill();ctx.fillStyle='white';ctx.textAlign='center';ctx.fillText((r.id??i)+({N:'↑',E:'→',S:'↓',W:'←'}[r.heading]||''),(r.x+.5)*size,(r.y+.6)*size);ctx.textAlign='start';}
 node('live-robots').textContent=robots.map((r,i)=>`Robot ${r.id??i}: (${r.x}, ${r.y}) ${r.heading}, battery ${r.battery}, cargo ${r.cargo??0}`).join('\n');
 if(frame){node('live-frame').textContent=`Tick ${frame.tick}\n`+(frame.messages||[frame.sense]).filter(Boolean).join('\n')+'\n'+(frame.actions||[frame.act]).filter(Boolean).join('\n');node('live-events').textContent=JSON.stringify(frame.events||[]);}
}
async function poll(id){let cursor=0,metadata;
 while(running){const response=await fetch(`/api/runs/${id}?cursor=${cursor}`);if(!response.ok)throw Error('The local run could not be read.');const job=await response.json();metadata=job.metadata||metadata;
 if(metadata&&!cursor)draw(metadata);for(const frame of job.frames)draw(metadata,frame);cursor=job.cursor;
 message(job.phase==='building'?'Building the current workspace…':`Live C execution · ${cursor} action rounds received`);
 if(job.phase==='error')throw Error(job.error);
 if(job.phase==='finished'){message(`${job.result.status} · ${job.result.ticks} action rounds · HIT ${job.result.hits} · BLOCKED ${job.result.blocked}`);node('saved-run').href=job.replay;node('saved-run').hidden=false;node('run-fingerprint').textContent='Controller SHA-256: '+job.executable_sha256;return;}
 await new Promise(resolve=>setTimeout(resolve,140));
 }
}
button.addEventListener('click',async()=>{button.disabled=true;running=true;node('saved-run').hidden=true;
 try{const response=await fetch('/api/runs',{method:'POST',headers:{'Content-Type':'application/json','X-Course-Token':token},body:JSON.stringify({choice:node('demo-choice').value})});const data=await response.json();if(!response.ok)throw Error(data.error||'The run could not start.');await poll(data.id);}catch(error){message(error.message);}finally{running=false;button.disabled=false;}
});
(async () => {
  message('Checking for the local course launcher…');
  try {
    const response = await fetch('../../api/config');
    if (!response.ok) throw Error();
    const config = await response.json();
    token = config.token;
    for (const [value, item] of Object.entries(config.catalog)) {
      const option = document.createElement('option');
      option.value = value;
      option.textContent = item.title;
      node('demo-choice').append(option);
    }
    node('live-controls').hidden = false;
    button.disabled = false;
    message('Ready to build and run the selected example on this computer.');
  } catch {
    message('Use the address printed by the local launcher for a new C run, or open a recording above.');
  }
})();
})();

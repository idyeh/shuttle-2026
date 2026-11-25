/* Reports stay in the browser; no files are uploaded. */
(() => {
const input=document.getElementById('evidence-files');if(!input)return;
const modules=new Map(),checks=new Map(),label=document.getElementById('evidence-status');
const make=(tag,text)=>{const e=document.createElement(tag);e.textContent=text;return e;};
function render(){
 const body=document.getElementById('module-evidence');body.replaceChildren();
 for(const r of modules.values()){const tr=document.createElement('tr');tr.append(make('td',r.module),make('td',r.source),make('td',r.state));body.append(tr);}
 const progress=document.getElementById('loop-evidence');progress.replaceChildren();
 for(let i=1;i<=12;i++){const id='L'+String(i).padStart(2,'0'),record=checks.get(id),item=document.createElement('li');
 item.append(make('strong',id+' · '),make('span',i===12?'Demonstration and individual explanation: review with your teacher.':record?(record.passed?'Public check passed':'Public check needs attention'):'No check report loaded'));progress.append(item);}
 document.getElementById('evidence-count').textContent=`${[...checks.values()].filter(x=>x.passed).length} of 11 code-check reports passed in the files you loaded.`;
}
input.addEventListener('change',async()=>{const errors=[];
 for(const file of input.files){try{
 if(file.size>1048576)throw Error('File exceeds 1 MiB.');const data=JSON.parse(await file.text());
 if(Array.isArray(data.modules)){
   if(data.modules.length>13||data.modules.some(r=>typeof r.module!=='string'||!['student','reference'].includes(r.source)||!['YOURS','REFERENCE','INCOMPLETE','UNVERIFIED'].includes(r.state)))throw Error('Not an ownership report.');
   modules.clear();for(const r of data.modules)modules.set(r.module,{module:r.module.slice(0,40),source:r.source,state:r.state});
 }else if(/^L(0[1-9]|1[01])$/.test(data.check)&&typeof data.passed==='boolean'){checks.set(data.check,{passed:data.passed});}
 else throw Error('Use an ownership report or an L01–L11 public check report.');
 }catch(error){errors.push(`${file.name}: ${error.message}`);}}
 render();label.textContent=errors.length?errors.join(' '):'Reports loaded locally. Compare them with the matching source version.';
});
document.getElementById('clear-evidence').onclick=()=>{modules.clear();checks.clear();input.value='';render();label.textContent='Reports cleared.';};render();
})();

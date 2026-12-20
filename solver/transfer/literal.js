// Independent literal-target closure and cost descent. Run with node literal.js.
"use strict";
function verify(ok) { if (!ok) throw Error("invariant failed"); }
const centers=[], wings=[];
for (let i=0;i<64;i++) {
    const p=[i>>4,(i>>2)&3,i&3];
    const n=p.filter(v=>v===0 || v===3).length;
    if (n===1) centers.push(p);
    if (n===2) wings.push(p);
}
function code(p) { return 16*p[0]+4*p[1]+p[2]; }
function action(fn,price) {
    const w=wings.map(p=>code(fn(p)));
    let bit=0;
    for (let i=0;i<24;i++) for (let j=0;j<i;j++) bit^=+(w[j]>w[i]);
    const masks=centers.map(p=>centers.map(code).indexOf(code(fn(p))));
    verify(new Set(masks).size===24 && !masks.includes(-1));
    const tab=new Uint32Array(768);
    for(let i=0;i<24;i++) tab[256*(i>>3)+(1<<(i&7))]=1<<masks[i];
    for(let x=0;x<768;x++) if(x&255)
        tab[x]|=tab[(x&768)+((x&255)&(x-1))] | tab[(x&768)+(x&-x)];
    return {tab,bit,price};
}
function turn(m,x) {
    return m.tab[x&255]|m.tab[256+(x>>8&255)]|m.tab[512+(x>>16)];
}
const group=[], moves=[];
for (let i=0;i<3;i++) for(let j=0;j<3;j++) if(i!==j) for(let bits=0;bits<8;bits++) {
    let a=action(p=>[p[i],p[j],p[3-i-j]].map((x,k)=>bits>>k&1?3-x:x),0);
    verify(!a.bit);
    group.push(a);
}
for(let a=0;a<3;a++)for(let l=0;l<4;l++)for(let h=l;h<4 && h-l<3;h++)for(let t=1;t<=3;t++){
    let m=action(p=>{
        let q=p.slice(), b=(a+1)%3,c=(a+2)%3;
        if(l<=p[a]&&p[a]<=h)for(let i=0;i<t;i++) [q[b],q[c]]=[3-q[c],q[b]];
        return q;
    },t===2?2:1);
    m.slice=l===h;
    m.wide=l===0 || h===3;
    moves.push(m);
}
verify(group.length===48 && moves.length===81);
const all=0xffffff, cache=new Map(), base=33554432;
function canonical(a,bc,parity) {
    let ties=cache.get(a);
    if(!ties){
        let best=all;
        ties=[];
        for (let op of group){
            let r=turn(op,a);
            if(r<best){best=r;ties=[];}
            if(r===best)ties.push(op);
        }
        cache.set(a,ties);
    }
    const r=turn(ties[0],a);
    let best=all;
    for(let m of ties){
        const s=turn(m,bc),x=s&r,y=s^x;
        const both=Math.min(x,x^r)|Math.min(y,y^r^all);
        best=Math.min(both,best);
    }
    return r*base+2*best+parity;
}
function apply(k,m) {
    const r=Math.floor(k/base),s=(k>>>1)&all;
    return canonical(turn(m,r),turn(m,s),(k&1)^m.bit);
}
const mask=fn=>centers.reduce((x,p,i)=>x|(+fn(p)<<i),0);
const a=mask(p=>p[0]===0||p[0]===3), b=mask(p=>p[1]===0||p[1]===3);
const root=canonical(a,b|mask(p=>p[0]===3),0);
function run(name){
    const alphabet=moves.filter(m=>name==="block"||m[name]);
    verify(alphabet.length===({block:81,slice:36,wide:54})[name]);
    const half=alphabet.filter(m=>m.price===2);
    const keys=[root],rows=new Map([[root,0]]), boundaries=[];
    function add(t) {
        if(!rows.has(t)){rows.set(t,keys.length); keys.push(t);}
    }
    for(let d=0;d<=2;d++){
        let start=keys.length;
        if(d) for(let i=0;i<start;i++)for(let m of alphabet)if(m.price===1)add(apply(keys[i],m));
        for(let i=0;i<keys.length;i++) for(let m of half)add(apply(keys[i],m));
        boundaries.push(keys.length);
    }
    verify(boundaries[0]===4);
    let D=new Uint8Array(keys.length).fill(255);
    D.fill(0,0,boundaries[0]);
    const hist=[];
    let sum=0;
    for(let d=0;d<40 && sum<keys.length;d++){
        let n=0;
        for(let i=0;i<keys.length;i++)if(D[i]===d){
            n++;
            let downhill=d===0;
            for(let m of alphabet){
                let j=rows.get(apply(keys[i],m));
                if(j===undefined){verify(m.price===1&&i>=boundaries[1]);continue;}
                if(i<boundaries[0])verify(j<boundaries[1]);
                if(m.price===2&&i<boundaries[1])verify(j<boundaries[1]);
                if(D[j]+m.price<=d)downhill=true;
                if(D[j]>d+m.price) D[j]=d+m.price;
            }
            verify(downhill);
        }
        hist.push(n);sum+=n;
    }
    verify(sum===keys.length);
    return [name,boundaries,hist];
}
for (const family of ["slice","wide","block"]) console.log(JSON.stringify(run(family)));

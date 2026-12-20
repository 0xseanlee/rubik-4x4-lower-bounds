// Outer-block quarters in the signed-cut coordinate. No external tables.
"use strict";
function check(x) { if(!x) throw Error("invariant failed"); }
const M=0xffffff, B=0x800000, K=0x2000000;
const positions=s=>s.split(" ").map(x=>x.split("").map(Number));
const C=positions("131 231 232 132 102 202 201 101 123 223 213 113 220 120 110 210 322 321 311 312 021 022 012 011");
const W=positions("133 031 230 332 100 002 203 301 013 020 310 323 233 032 130 331 200 001 103 302 023 010 320 313");
function perm(P,fn){
    let v=P.map(p=>P.findIndex(q=>q.every((x,i)=>x===fn(p)[i])));
    check(!v.includes(-1)&&new Set(v).size===24);
    return v;
}
function table(v){
    const t=new Uint32Array(768);
    for(let i=0;i<24;i++)t[256*(i>>3)+(1<<(i%8))]=1<<v[i];
    for(let a=0;a<768;a+=256)for(let i=1;i<256;i++)t[a+i]=t[a+(i&(i-1))]|t[a+(i&-i)];
    return t;
}
function image(t,m){return t[m&255]|t[256+(m>>8&255)]|t[512+(m>>16)];}
function act(fn){
    let v=perm(W,fn),bit=0;
    for(let i=0;i<24;i++)for(let j=0;j<i;j++)bit^=+(v[j]>v[i]);
    return {c:table(perm(C,fn)),w:table(v),bit};
}
const rigid=[],sym=[],moves=[],stage=[];
function rotation(a,l,h,t){
    return act(p=>{
        const q=p.slice(),b=(a+1)%3,c=(a+2)%3;
        if(l<=p[a]&&p[a]<=h)for(let j=0;j<t;j++)[q[b],q[c]]=[3-q[c],q[b]];
        return q;
    });
}
for(let a=0;a<3;a++){
    rigid.push(rotation(a,0,3,1));
    for(let i=0;i<4;i++)for(let j=i;j<4&&j-i<3;j++)stage.push(rotation(a,i,j,2));
    for(let pair of [[0,0],[3,3],[2,3]])for(let t of [1,3]){
        const m=rotation(a,pair[0],pair[1],t);
        moves.push(m);
        if(a!==0&&pair[0]===pair[1])stage.push(m);
    }
}
for(let a=0;a<3;a++)for(let j=1;j<=2;j++)for(let bits=0;bits<8;bits++){
    const f=act(p=>[p[a],p[(a+j)%3],p[(a+3-j)%3]].map((x,i)=>bits>>i&1?3-x:x));
    check(!f.bit);
    sym.push(f);
}
function orbit(first,gen,op){
    let z=new Set([first]);
    for(let v of z)for(let m of gen)z.add(op(v,m));
    return z;
}
function norm(w){return w<B?w:w^M;}
const splits=[15,51,60,90,102,105];
let pools=orbit(15,stage,(x,m)=>image(m.c,x<<16)>>>16);
check(pools.size===12&&splits.every(x=>pools.has(x)&&pools.has(x^255)));
let low=orbit(1,stage,(x,m)=>image(m.w,x));
check(low.size===12&&Array.from(low).reduce((x,y)=>x|y)===4095);
function center(a,b,c,p){
    return a*K+2*(Math.min(b,b^M^a)|Math.min(c,c^a))+p;
}
function advance(x,m){
    const a=Math.floor(x/K),bc=(x>>>1)&M;
    return center(image(m.c,a),image(m.c,bc&(M^a)),image(m.c,bc&a),(x&1)^m.bit);
}
const starts=splits.map(x=>center(0xff0000,255,x<<16,0));
const seeds=starts.map(x=>[x,4095]);
for(let [x,w] of seeds)for(let m of rigid){
    const y=advance(x,m), v=norm(image(m.w,w));
    if(!seeds.some(([t,s])=>t===y&&s===v))seeds.push([y,v]);
}
check(seeds.length===18);
for(let m of sym)for(let [x,w] of seeds)
    check(seeds.some(([y,z])=>y===advance(x,m)&&z===norm(image(m.w,w))));
for(let i=0;i<18;i++)for(let t of ["c","w"])for(let k=0;k<24;k++)
    check(image(moves[i^1][t],image(moves[i][t],1<<k))===1<<k);
// Keep centers in a collision-resolved hash. A sortable exact integer
// stores (slot,cut). Every entry in a slot shares the *full* center key.
const size=1<<21;
const keys=new Float64Array(size);
let used=0;
function slot(x,insert){
    let i=(Math.imul(x,0x81da76dd)^Math.imul(Math.floor(x/0x200000),0xfeb352d9))>>>11;
    while(keys[i]!==0&&keys[i]!==x)i=(i+1)&(size-1);
    if(insert&&!keys[i]){ keys[i]=x;used++;check(used<size*0.85); }
    return i;
}
const initial=seeds.map(([x,w])=>slot(x,true)*B+w);
let cells=Float64Array.from(initial), n=cells.length;
const first=new Uint32Array(size),num=new Uint32Array(size);
for(let d=1;d<=5;d++){
    const next=new Float64Array(n*19);
    next.set(cells.subarray(0,n));
    let j=n,i=0;
    while(i<n){
        const pos=Math.floor(cells[i]/B);
        let k=i+1;
        while(k<n&&Math.floor(cells[k]/B)===pos)k++;
        for(let m of moves){
            const p=slot(advance(keys[pos],m),true)*B;
            for(let r=i;r<k;r++)next[j++]=p+norm(image(m.w,cells[r]&(B-1)));
        }
        i=k;
    }
    check(j===next.length);
    next.sort();cells=next;n=0;
    for(let j=0;j<cells.length;j++)if(!j||cells[j]!==cells[j-1])cells[n++]=cells[j];
    console.log("back",d,used,n);
}
for(let i=0;i<n;i++){
    const p=Math.floor(cells[i]/B);
    if(!num[p])first[p]=i;
    num[p]++;
}
// Choose a subset of 2-move prefixes. A kept path always has a real
// 2-letter prefix. Equality of a signature is used only to save work.
// Omitting additional paths would be safe for this positive certificate.
const one=new Uint8Array(24).map((_,i)=>i);
function permutation(m){return one.map(i=>31-Math.clz32(image(m.w,1<<i)));}
const maps=moves.map(permutation), smaps=sym.map(permutation);
function reduced(x){
    const fixed=sym.map((g,i)=>advance(x,g)===x?i:-1).filter(i=>i>=0);
    const labels=new Set(), keep=[];
    for(let i=0;i<18;i++)for(let j=0;j<18;j++){
        const v=advance(advance(x,moves[i]),moves[j]);
        const p=maps[i].map(k=>maps[j][k]);
        if(labels.has(String.fromCharCode(...p)+v))continue;
        keep.push([i,j,v]);
        for(let a=0;a<48;a++){
            const y=advance(v,sym[a]);
            const q=p.map(k=>smaps[a][k]);
            for(let b of fixed){
                const r=smaps[b].map(k=>q[k]);
                labels.add(String.fromCharCode(...r)+y);
            }
        }
    }
    return keep;
}
function cover(id){
    const x=starts[id], hit=new Uint8Array(B);
    let pairs=0;
    const undo=new Array(5);
    function test(v,d){
        const k=slot(v,false),a=first[k],b=a+num[k];
        if(b===a)return;
        pairs+=b-a;
        const u=undo[0],w=undo[1],y=undo[2],z=undo[3],t=undo[4];
        for(let i=a;i<b;i++){
            let cut=cells[i]&(B-1);
            if(d>=5)cut=image(t,cut);
            if(d>=4)cut=image(z,cut);
            if(d>=3)cut=image(y,cut);
            if(d>=2)cut=image(w,cut);
            if(d>=1)cut=image(u,cut);
            hit[norm(cut)]=1;
        }
    }
    function walk(v,d,last){
        test(v,d);
        if(d===5)return;
        for(let j=0;j<18;j++){
            if((last/6|0)===(j/6|0)&&(j<last||j===(last^1)))continue;
            undo[d]=moves[j^1].w;
            walk(advance(v,moves[j]),d+1,j);
        }
    }
    test(x,0);
    for(let i=0;i<18;i++){
        undo[0]=moves[i^1].w;
        test(advance(x,moves[i]),1);
    }
    const choices=reduced(x);
    for(let [i,j,v] of choices){
        undo[0]=moves[i^1].w;
        undo[1]=moves[j^1].w;
        walk(v,2,18);
    }
    let st=sym.filter(m=>advance(x,m)===x);
    for(let i=0;i<B;i++)if(hit[i])for(let m of st)hit[norm(image(m.w,i))]=1;
    let count=0;
    for(let i=0;i<B;i++)count+=hit[i];
    console.log("split",splits[id],"prefixes",choices.length,"joins",pairs,"hits",count);
    return hit;
}
// A missed pairing has 1024 cuts of one class. At each such cut,
// the matching with its complement satisfies every two-pair constraint.
function peel(id,hit){
    const allowed=new Uint16Array(1728), stack=new Uint16Array(12*13);
    const left=new Uint32Array(12),right=new Uint32Array(12);
    function count(x){
        x-=x>>>1&0x55555555;
        x=(x&0x33333333)+(x>>>2&0x33333333);
        return (((x+(x>>>4))&0x0f0f0f0f)*0x01010101)>>>24;
    }
    function extend(todo,off){
        let i=-1,best=13;
        for(let r=todo;r;r&=r-1){
            const j=31-Math.clz32(r&-r),n=count(stack[off+j]);
            if(n<best){best=n;i=j;}
        }
        check(best>0&&i>=0);
        todo^=1<<i;
        if(!todo)return true;
        for(let m=stack[off+i];m;m&=m-1){
            const col=31-Math.clz32(m&-m);
            let r=todo;
            for(;r;r&=r-1){
                const j=31-Math.clz32(r&-r);
                const v=stack[off+j]&allowed[144*i+12*j+col];
                if(!v)break;
                stack[off+12+j]=v;
            }
            if(!r&&extend(todo,off+12))return true;
        }
        return false;
    }
    function possible(h){
        let a=0,b=0;
        for(let t=1;t<=M;t<<=1){if(t&h)left[a++]=t;else right[b++]=t;}
        check(a===12&&b===12);
        stack.fill(4095,0,12);
        for(let i=0;i<12;i++)for(let j=0;j<i;j++){
            const x=h^left[i]^left[j],pos=144*i+12*j;
            let support=0;
            for(let k=0;k<12;k++){
                const s=x^right[k];
                let mask=0;
                for(let l=0;l<k;l++)if(!hit[norm(s^right[l])]){
                    mask|=1<<l;
                    allowed[pos+l]|=1<<k;
                }
                allowed[pos+k]=mask;
                if(mask)support|=mask|(1<<k);
            }
            stack[i]&=support; stack[j]&=support;
            if(!stack[i]||!stack[j])return false;
            for(let k=0;k<12;k++)allowed[144*j+12*i+k]=allowed[pos+k];
        }
        return extend(4095,0);
    }
    const ops=sym.filter(m=>advance(starts[id],m)===starts[id]);
    const seen=new Uint8Array(B),orbitOf=new Uint32Array(ops.length);
    let previous=1352078;
    for(let pass=1;pass<=10;pass++){
        seen.fill(0);
        let total=0,kept=0,reps=0;
        for(let h=0;h<B;h++){
            if(hit[h]||seen[h]||count(h)!==12)continue;
            let k=0;
            for(let op of ops){
                const s=norm(image(op.w,h));
                check(!hit[s]);
                if(!seen[s]){orbitOf[k++]=s;seen[s]=1;}
            }
            total+=k;reps++;
            if(possible(h))kept+=k;
            else for(let i=0;i<k;i++)hit[orbitOf[i]]=1;
        }
        console.log("residual",splits[id],pass,total,reps,kept);
        if(pass>1)check(total===previous);
        if(kept<1024)return;
        check(kept<total);previous=kept;
    }
    throw Error("incomplete");
}
for(let id of [0,1,2,3])peel(id,cover(id));
for(let [i,j] of [[1,5],[2,4]])check(sym.some(m=>advance(starts[i],m)===starts[j]));
console.log("All six splits covered.");

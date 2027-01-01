const sharp = require('sharp');
const fs = require('fs');
fs.mkdirSync('build', {recursive:true});
const W=72,H=78;
async function icon(focus) {
 const ink=focus?'white':'black',paper=focus?'black':'white';
 const name='icons/desktop_app_spider'+(focus?'_f':'');
 const svg=`<svg xmlns="http://www.w3.org/2000/svg" width="${W}" height="${H}" viewBox="0 0 104 112">
 <rect width="104" height="112" fill="white"/>
 <g stroke="black" stroke-width="4" fill="white">
 <rect x="13" y="12" width="68" height="90" rx="8" transform="rotate(-13 47 57)"/>
 <rect x="25" y="9" width="70" height="94" rx="8" fill="${paper}"/>
 </g>
 <g fill="${ink}">
 <path id="spade" d="M37 16C35 19 29 22 31 26Q33 30 36 27L34 31H40L38 27Q42 30 43 26C45 22 39 19 37 16Z"/>
 <path transform="rotate(180 60 56)" d="M37 16C35 19 29 22 31 26Q33 30 36 27L34 31H40L38 27Q42 30 43 26C45 22 39 19 37 16Z"/>
 <path d="M59 10H61V42H59Z"/>
 <g fill="none" stroke="${ink}" stroke-linecap="round" stroke-linejoin="round" stroke-width="3.7">
 <path d="M54 49L45 42 43 32 M52 54L39 49 35 40 M52 59L39 62 35 71 M53 64L45 72 43 82"/>
 <path transform="translate(120 0) scale(-1 1)" d="M54 49L45 42 43 32 M52 54L39 49 35 40 M52 59L39 62 35 71 M53 64L45 72 43 82"/>
 </g>
 <ellipse cx="60" cy="50" rx="11" ry="13"/>
 <circle cx="60" cy="65" r="9"/>
 </g>
 <g fill="${paper}"><circle cx="56.5" cy="66" r="2"/><circle cx="63.5" cy="66" r="2"/></g>
 <path d="M54 49Q54 44 59 42" stroke="${paper}" fill="none" stroke-width="2.4" stroke-linecap="round"/>
 </svg>`;
 const raw=await sharp(Buffer.from(svg),{density:576}).resize(W,H).greyscale().removeAlpha().raw().toBuffer();
 if(raw.length!==W*H)throw Error('stride');
 const bmp=Buffer.alloc(1078+W*H);
 bmp.write('BM');for(const [i,v] of [[2,bmp.length],[10,1078],[14,40],[18,W],[22,H],[34,W*H],[38,2835],[42,2835],[46,256]])bmp.writeUInt32LE(v,i);
 bmp.writeUInt16LE(1,26);bmp.writeUInt16LE(8,28);
 for(let i=0;i<256;i++)bmp.fill(i,54+4*i,57+4*i);
 for(let y=0;y<H;y++)raw.copy(bmp,1078+(H-y-1)*W,y*W,(y+1)*W);
 fs.writeFileSync(name+'.bmp',bmp);
 await sharp(raw,{raw:{width:W,height:H,channels:1}}).png().toFile('build/'+(focus?'pressed':'normal')+'.png');
}
Promise.all([icon(false),icon(true)]).catch(e=>{console.error(e);process.exitCode=1});

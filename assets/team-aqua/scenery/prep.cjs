const sharp=require("sharp");
(async()=>{for(let [n,name,w,h,x,y,key] of [[3,"Wilds",608,256,0,0,[255,200,8]],[12,"Farm",253,178,0,0,[255,255,255]],[14,"Shore"],[19,"Lava",512,224,16,16,[195,195,195]],[19,"Cavern",320,240,16,240,[195,195,195]],[11,"Seasons",2176,1024,0,0],[13,"Workshop"],["greenery","Garden"]]){
let im=sharp("maps/"+n+".png").ensureAlpha()
if(w)im=im.extract({left:x,top:y,width:w,height:h})
if(n===14)im=im.resize(288,64,{kernel:'nearest'})
let {data:d,info:{width,height}}=await im.raw().toBuffer({resolveWithObject:true})
if(n===3)key=Array.from(d.slice(4*400,4*400+3))
if(key)for(let i=0;i<d.length;i+=4)if(key.every((v,j)=>d[i+j]==v)||(n===19&&d[i]==d[i+1]&&d[i]==d[i+2]&&d[i]>=180))d[i+3]=0
await sharp(d,{raw:{width,height,channels:4}}).png().toFile("src/Loose/Scenery/"+name+".png")
}})()

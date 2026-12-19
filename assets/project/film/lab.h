#include "room.h"
void Frame::chip(F u,bool broken){
 wash(0,1200,0x0e2732,0x050d1e);
 in(360,600,-.26+.23*u,1.15+.38*sm(u));
 for(int i=0;i<4;i++){
  in(0,0,i*pi/2);
  for(int j=-10;j<11;j++){
   int n=j+10;F y=136+j*13,x=111+rnd(n*231+i)*161;
   K col=j%3==1?0x548182:0x38616a;
   pen(ink,7,{141,j*13,x,j*13,x+54,j*15+57,530,j*15+57});
   pen(col,3,{141,j*13,x,j*13,x+54,j*15+57,530,j*15+57});
   F pos=fract(t*.47+rnd(n+i*7))*385+135;
   F py=j*13+sat((pos-x)/54)*(57+j*2);
   if(!broken||u<.29||i==2){glow(gold,pos,py,16,.68);circ(paper,pos,py,2.4);}
   if(j%3==0)el(gold,x+54,j*15+57,6,6,1,1.5);
   box(0x799395,136,j*13-4,35,9,1,2,1.4);box(0xcdd4ba,157,j*13-4,9,9,.76);
  }
  for(int j=-3;j<=3;j++){
   F y=j*70;box(ink,272,y,56,27,1,3);box(0x9c7761,280,y+1,40,25);
   box(0xb2b4a2,272,y,10,27);box(0xb2b4a2,319,y,10,27);
  }
  out();
 }
 box(ink,-147,-147,294,294,1,14,3);box(0x1f3643,-137,-137,274,274,1,8,2,0x66717a);
 poly(0x2a4652,{-133,-133,125,-133,-130,75});
 for(int i:{-1,1})for(int j:{-1,1})circ(0x111e29,117*i,117*j,8);
 F p=broken?sm((u-.21)/.13):0;
 K col=blend(teal,coral,p);
 latin("FDS",0,-21,78,0xa1b9b0,2,.5,1,true);
 latin("MEMORY",0,12,19,0x92a7a3,3);
 for(int j=-3;j<=3;j++)box(col,24*j-9,49,18,30,j==0?.5+.5*sinf(t*15):1,1);
 glow(col,0,63,147,p*(.57+.24*sinf(t*17)),.65);
 if(p>0){
  ring(coral,0,0,184+18*(1-p),3,.58*p);
  for(int j=0;j<4;j++)ring(coral,0,0,196,6,p,j*pi/2+t*.25,j*pi/2+.32+t*.25);
 }
 out();
}
void Frame::keys(F u){
 wash(0,1300,0x102637,0x513636);
 in(332,230,.02,.75);console(u,true);out();
 poly(0x795245,{-80,393,780,380,780,1285,-70,1285});for(int i=0;i<56;i++)pen(0x452d32,.75+2*rnd(71*i),{0,400+16*i,720,388+16*i},.6);
 in(354,685,-.13,1.13,.91);
 box(0x111e2b,-431,-215,863,496,1,23,6);
 box(0x293741,-431,-230,860,480,1,19,4);
 F press=ramp(.28,.42,u)*(1-ramp(.59,.79,u));
 for(int i=0;i<6;i++)for(int j=0;j<11;j++){
  bool enter=(j==5&&i==2);
  if(j==6&&i==2)continue;
  F x=-410+76*j,y=-208+75*i,w=enter?142:66;
  box(0x121721,x,y+6,w,65,1,7,3);
  K k=enter?blend(0xf19946,teal,press):i<1?0x585559:0x849096;
  box(k,x,y+(enter?press*12:0),w,57,1,7,3);
  pen(0xf6e1b9,1.8,{x+6,y+5+(enter?press*12:0),x+w-8,y+5+(enter?press*12:0)},.66);
  if(enter)latin("SEND",x+w/2,y+38+press*12,31,ink,2,.5,1,true);
  else if(i==0)latin(to_string(j),x+31,y+37,24,light);
  else{string letter="QWERTYUIOPASDFGHJKLZXCVBNM";latin(letter.substr((i*8+j)%26,1),x+27,y+32,25,ink);}
 }
 glow(gold,75,-48,162,.34);glow(teal,50,-43,198,press*.5);
 out();
 // articulated reaching hand
 in(330+76*(1-sm(u*2.65))+22*sm((u-.56)*2.5),581+43*press+128*(1-ramp(.05,.38,u))+96*ramp(.6,1,u),-.12+.24*u);
 mv(110,494);curve(95,428,-3,380,-28,308);curve(-73,205,-84,172,-43,163);curve(-29,160,-9,192,7,203);
 ln(-8,49);curve(-13,-9,42,-15,53,32);ln(77,144);
 curve(89,97,128,113,147,155);curve(164,125,205,136,212,168);curve(249,156,282,189,297,252);
 ln(336,379);ln(405,483);ln(193,571);finish(0xbe7454,1,ink,5);
 mv(7,206);ln(-8,49);curve(-8,1,36,3,45,22);curve(16,42,32,97,44,148);ln(28,219);finish(0xffb873,.82);
 poly(0x8a4b43,{32,349,100,374,152,405,265,388,330,359,380,462,130,510});
 for(int j=0;j<3;j++){
  F x=j*66+74,y=133+j*16;
  bez(0x64353a,4,{x,y,x+13,y+31,x+26,y+60,x+36,y+118});
  bez(0xebb176,4,{x+8,y,x+33,y-40,x+52,y+6,x+63,y+36});
 }
 bez(0x88443a,3,{6,87,12,93,40,81,48,77});bez(0x8c453b,3,{9,107,29,105,39,103,45,99});
 poly(0x1c344a,{79,450,359,357,514,681,244,778},1,6);poly(0x485d66,{80,449,362,352,392,416,107,512},1,5);
 pen(0xb5b5ad,3,{92,455,360,364});circ(0x192333,142,463,15);out();
}
void Frame::memory(F u){
 in(370,605,-.07+.09*u,1.03+.11*u);
 box(ink,-412,-585,826,1121,1,18,8,slate);box(0x0d202e,-385,-552,774,1052);
 for(int i=-13;i<=13;i++)pen(0x38515d,1,{i*30,-546,i*30,500},.26);
 for(int i=-18;i<=16;i++)pen(0x395361,1,{-396,i*30,396,i*30},.26);
 latin("FDS   /   MEMORY",0,-326,23,0x93b5bb,3);
 F sel=sm((u-.28)/.21),split=sm((u-.53)/.15);F blink=.66+.29*sinf(t*9);
 int locs[]={1,5,3};
 for(int j=0;j<3;j++){
  F y=-25+j*105;box(0x0a1520,-254,y-41,508,82,1,7,2,0x537386);
  for(int i=0;i<7;i++){
   F x=-209+i*70;
   if(i==locs[j]){
    box(0x122d34,x-30,y-30,60,60,1,4,2.2,blend(0x395c62,teal,sel*blink));
    pen(teal,2,{x-9,y,x+9,y},sel);pen(teal,2,{x,y-9,x,y+9},sel);
   }else{
    box(0x354c5d,x-30,y-30,60,60,1,4);
    for(int a=0;a<5;a++)pen(0x698392,2,{x-19,y-15+a*7,x+18-rnd(j*100+i*4+a)*16,y-15+a*7},.63);
   }
  }
 }
 box(0x351e2a,-121+41*sin(u*twopi*3)*sm((u-.08)*7)*sm((.51-u)*8),-240+25*sq(sin(u*twopi*3)*sm((u-.08)*7)*sm((.51-u)*8)),242,101,1,10,3,coral);
 latin("!",0,-168,56,coral,0,.5,split,true);
 for(int j=0;j<3;j++){
  F step=sm((u-.583-j*.073)/.19);
  F x1=-209+70*locs[j],y1=-25+j*105,x=(j-1)*(66+60*split),y=-189;
  F shift=sin(u*twopi*3)*sm((u-.08)*7)*sm((.51-u)*8); F X=x+41*shift+(x1-x)*step+sin(step*pi)*(j==1?126:-65),Y=y+25*sq(shift)+(y1-y)*step;
  bez(teal,2.5,{x,y,x,y+94,x1,y1-121,x1,y1},.48*split);
  K k=blend(gold,teal,step);
  box(k,X-30,Y-30,60,60,1,5,2);glow(k,X,Y,78,.46);
  latin(string(1,'A'+j),X,Y+14,43,ink,0,.5,1,true);
 }
 if(u>.93){latin("READY",0,310,37,teal,4,.5,up((u-.93)/.065),true);}
 out();
}

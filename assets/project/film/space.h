#include "pencil.h"
void Frame::probe(F ang,F flash){
 // asymmetrical booms, radioisotope power supply, folded insulation
 pen(ink,6,{-22,92,-260,373});pen(0xbf9265,2,{-22,91,-260,373});
 pen(ink,6,{24,104,276,356});pen(0xe2b477,2,{24,102,276,356});
 in(-48,70,2.48);
 for(int i=0;i<17;i++){
  F x=i*29,a=17-i*.85,b=a-.85;
  pen(ink,6,{x,-a,x+29,-b,x,a,x+29,b,x,-a});pen(0xe0bf87,2,{x,-a,x+29,-b,x,a,x+29,b,x,-a});
 }
 pen(0x7898a4,2,{0,17,493,2});box(0x1e3851,477,-9,30,16,1,2,2);
 out();
 in(64,91,.40);
 for(int i=0;i<5;i++){
  int x=45*i;
  pen(ink,10,{x,23,x+45,-24,x,-24,x+45,23,x,23});
  pen(0xb7a27b,3,{x,23,x+45,-24,x,-24,x+45,23,x,23});
 }
 box(0x253845,202,-47,42,80,1,4,3);
 box(0x6c787a,207,-41,28,71);
 box(0xb18d4b,201,-15,41,19);
 in(218,-41,-.27);
 box(0x273d51,0,-6,51,29,1,3,2);el(0xa2b5ad,51,8,8,17,1,2);el(ink,53,8,6,12);el(0x489fc1,54,6,3,6);out();out();
 in(-64,94,2.94);
 pen(ink,24,{0,0,220,0});pen(0xb8bbc0,10,{0,0,220,0});pen(0xefba57,3,{0,-5,220,-5});
 for(int j=0;j<3;j++){
  in(67+58*j,0);box(ink,0,-23,55,46,1,5,3);
  for(int l=0;l<10;l++){
   box(l%2?0x7a8182:0x222b39,4+l*5,-24,3,48);box(0xbcb6a1,4+l*5,15,3,9);}
  box(0x364658,2,-15,50,7);box(0xe3a753,2,19,50,3);out();
 }
 out();
 poly(0x1c2939,{-102,6,-79,109,-36,146,40,142,101,104,104,7},1,4);
 poly(0x906038,{-94,13,-78,105,-39,132,-37,41},1,2);
 poly(0xe4943e,{-94,15,-78,105,-52,57,-36,119,-20,39});
 poly(0x486071,{39,55,93,18,95,102,48,130});
 for(int j=0;j<21;j++){
  int a=70*j+5;F x=rnd(a)*126-67,y=rnd(a+11)*64+47;
  poly(j%3==0?0x493e37:0xe6a647,{x,y,x+7+rnd(a+21)*22,y+2,x+19,y+15+rnd(a+1)*18},.18+.55*rnd(a+2));
 }
 for(int j=0;j<3;j++){
  F x=-31+28*j;box(0x142235,x,68,23,56,1,1,1.6,0x826942);for(int l=0;l<7;l++)pen(0x91a2ab,1,{x+1,72+7*l,x+20,72+7*l},.64);
 }
 el(0x77542a,-59,88,18,27,1,2);el(0xfac656,-61,86,15,25,1,1);el(0xa16529,-61,86,11,18,.88);
 pen(gold,1.4,{-68,82,-60,74,-59,94,-54,80});circ(paper,-61,87,2);
 box(0x101f2f,-24,132,36,12,1,2,1);
 el(0x34465a,-6,145,13,5,1,1);
 // parabolic high-gain antenna
 F high=57+22*ang,base=-38;
 mv(-191,base);curve(-164,104,136,112,191,base);ln(-191,base);finish(0x526a7a,1,ink,4);
 mv(-190,base);curve(-154,64,-74,74,-4,72);ln(-34,1);ln(-190,base);finish(0x8396a1);
 for(int j=-4;j<=4;j++){F x=j*36;pen(0x263b51,2,{x,base+2,x*.69,base+104-sq(j)*2.65},.6);}
 el(0xf1e5ca,0,base,193,high+5,1,4);
 in(0,base,0,1,high/188);
 circ(0x52677a,0,0,185);in();ellipse(0,0,184,184);cairo_clip(c);
 grad(-182,-36,136,66,0xffefce,0x7d99a3);cairo_paint(c);
 circ(0xffe8b8,-69,13,174,.4);
 for(int j=0;j<28;j++){
  F a=j*twopi/28;pen(0x394957,1.45,{0,8,189*cos(a),189*sin(a)},.31);
  if(j%3==0)poly(0xfff6d6,{0,5,184*cos(a),184*sin(a),184*cos(a+.225),184*sin(a+.225)},.14);
 }
 ring(0x707577,0,0,166,2,.42);ring(0xc2c4b5,0,0,150,1.2,.47);ring(0x2a3954,0,0,184,5);
 out();
 el(0x344955,0,18,51,47,1,4);el(0x75848b,0,19,35,34);
 out();
 for(int i:{-1,1}){
  pen(ink,6,{i*154,base+high*.42,0,-172});pen(paper,2.8,{i*154+1,base+high*.42,1,-172});
  pen(ink,4,{i*31,base+high*.92,0,-172});pen(0xa7aea2,2,{i*31+1,base+high*.92,1,-172});
  pen(ink,3,{i*124,base-high*.62,0,-172});
 }
 pen(0x425265,9,{0,base,0,-161});pen(0xf4cc8e,4,{-3,base,-3,-161});
 box(0x344859,-13,-184,26,32,1,3,2);box(0xfcd58a,-16,-186,32,7,1,1,2);
 pen(0xbba589,3,{0,-187,0,-211});el(0x5c615f,0,-207,7,4,1,1);
 circ(paper,-6,-184,2);glow(gold,-160,base-3,82,.26);glow(0x9ddef9,145,base+21,61,.25);
 glow(gold,0,-209,88,.68*flash);sparkle(0,-209,28,flash,paper);
}
void Frame::dsn(F u,bool dusk){
 F z=sm(u);F sunx=510-32*u,suny=492+43*u;
 if(dusk)wash(0,795,0x172443,0xf3975a);else wash(0,766,0x081328,0x4d7f90);
 for(int j=0;j<291;j++)circ(paper,720*rnd(31*j),735*rnd(174*j),.4+rnd(971*j),(.9-.7*dusk)*rnd(81*j+43));
 if(dusk){glow(0xffbe69,sunx,suny,392,.87);circ(0xffefb0,sunx,suny,62);glow(0xffcc66,sunx,suny,278,.51,.115);}
 else{circ(0xffe9c9,551,258,45);circ(0x1d354a,568,236,49);glow(0xffe7bc,540,256,121,.19);}
 for(int j=0;j<18;j++){
  F y=361+364*rnd(j*719),x=790*rnd(j*21)-134+u*34;
  poly(dusk?0xfed191:0xa4cad0,{x,y,x+110,y-5,x+138,y-13,x+173,y-9,x+187,y-4,x+276,y},.09+.18*rnd(j*41));
 }
 for(int j=0;j<5;j++){
  K k=blend(dusk?0xb3654d:0x51758a,0x0d1929,j*.225);
  mv(-10,1300);for(int i=-1;i<26;i++){F x=i*31;F y=561+65*j+noise(i*.23,j+36)*115+rnd(i*812+j)*23;ln(x,y);}
  ln(780,1300);finish(k);
 }
 auto dish=[&](F x,F y,F s,F angle){
  in(x,y,0,s);
  K dim=dusk?0x42303b:0x1c3447,edge=dusk?0xffce82:0xacc7c8,mid=dusk?0xbb6850:0x668998;
  box(ink,-58,19,119,227);poly(dim,{-38,14,46,8,64,210,-61,210});
  for(int j=0;j<5;j++)pen(ink,7,{-41-j*4,23+39*j,43+j*4,62+39*j,48+j*4,25+39*j,-48-j*4,62+39*j});
  pen(mid,4,{37,17,61,211});box(ink,-118,199,240,39,1,2);box(mid,-110,199,222,6);box(dim,-152,236,306,41);
  for(int j=-4;j<=4;j++)box(j%3==0?gold:ink,j*31,246,17,12);
  pen(ink,19,{-56,44,-31,-51,61,42});circ(ink,0,0,42);circ(mid,0,0,29);circ(dim,0,0,24);
  in(0,0,angle);
  for(int j=-7;j<=7;j++){
   F X=j*34,Y=-166+127*(1-sq(X/242));pen(ink,4,{0,0,X,Y,X*.82,Y+38,0,0});
   pen(mid,2,{X,Y,X*.82,Y+40});
  }
  mv(-247,-170);curve(-180,10,180,10,247,-170);ln(-247,-170);finish(dim,1,ink,5);
  for(int j=-7;j<=7;j++){
   F x=j*32;pen(ink,3,{x,-164,x*.68,-36-x*x*.00116});
  }
  el(mid,0,-170,248,62,1,5);el(edge,0,-176,241,51,.8);el(mid,0,-164,228,35,.95);
  for(int i=-6;i<7;i++)pen(dim,1.5,{0,-138,i*38,-176-45*sqrtf(1-sq(i/7.f))},.57);
  for(int i:{1,-1}){
   pen(ink,7,{i*199,-143,0,-399,i*83,-118});pen(edge,2.5,{i*198+2,-142,2,-398,i*83+2,-118});
   pen(dim,4,{i*177,-192,0,-390});pen(ink,4,{i*103,-268,i*37,-270,i*144,-208,i*56,-208});
  }
  box(ink,-21,-409,42,37,1,3);box(mid,-17,-401,33,14);circ(coral,0,-415,6);glow(coral,0,-415,42,.6+.34*cos(6*t));
  if(!dusk){for(int j=0;j<4;j++){F k=fract(t*.47+j*.25);ring(teal,0,-412,42+k*477,2.5,.55*(1-k),-2.26,-.89);}}
  out();out();
 };
 dish(64,812,.28,-.42+u*.07);dish(642,781,.31,.32);dish(320,746,1.12,.29+.24*z);
 for(int j=0;j<42;j++){F x=720*rnd(j+411),y=955+117*rnd(91*j);circ(gold,x,y,1+rnd(339*j)*2.5);glow(gold,x,y,16,.42);}
 mv(-40,1330);for(int j=0;j<46;j++)ln(j*17,1050+102*noise(.14*j+u*.8,63));ln(760,1350);finish(0x091321);
 if(dusk)glow(0xffac54,sunx,suny,296,.37);
}
void Frame::route(F u,bool delay){
 space(.36,1.3);
 if(!delay){
  earth(153-272*up(u),1104+63*u,533-136*u,.1+u*.25);
  in(533+36*u,339-28*u,-2.7,.31+.03*u);probe(.4);out();
  F dist=up(.18+u*1.15);
  for(int i=0;i<43;i++){F a=i/43.f;if(a>dist)break;F x=83+439*a,y=927-471*a;pen(0xf8c26f,2.5,{x,y,x+6,y-6},.66);}
  glow(ink,355,628,367,.96,.55);
  latin("24",344,634,173,gold,0,.5,up(u*3),true);
  dev("अरब किलोमीटर से भी दूर",360,711,37,paper,.5,ramp(.13,.31,u),3);
 }else{
  earth(164,1034,258,.05+.08*u);in(500,275,-2.72,.51);probe(.25,.67);out();
  F x0=207,y0=771,x1=461,y1=393,prog=sat(u);
  F dx=x1-x0,dy=y1-y0;
  for(int i=0;i<29;i++){F x=x0+dx*i/29,y=y0+dy*i/29;pen(0xbddefa,2,{x,y,x+3.7,y-5.5},.58);}
  F a=prog<.52?sm(prog/.48):1-sm((prog-.52)/.475);
  F X=x0+a*dx,Y=y0+a*dy;K col=prog<.52?gold:teal;
  pen(col,4,{prog<.52?x0:x1,prog<.52?y0:y1,X,Y},.87);
  glow(col,X,Y,97,.95);sparkle(X,Y,42,1,paper);
  for(int i=0;i<3;i++){F p=fract(t*.92+i/3.f);ring(col,X,Y,11+p*54,2,(1-p)*.84);}
  F x=prog<.52?176:523,y=prog<.52?431:713;
  in(x,y);circ(ink,0,0,98,.85);ring(col,0,0,93,1.6,.67);ring(col,0,0,99,5,1,-pi/2,-pi/2+twopi*sat(prog<.52?prog/.49:(prog-.52)/.47));
  latin("22.5",0,9,68,paper,1,.5,1,true);dev("घंटे",0,44,27,col);out();
 }
}

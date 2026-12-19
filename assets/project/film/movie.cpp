#include "lab.h"
void Frame::subs(){
 int j=0;for(int k=0;k<lines.size();k++)if(t>=lines[k].first-.04)j=k;
 if(t<.22)return;
 F start=lines[j].first-.06,end=j==lines.size()-1?60.f:lines[j+1].first-.065;
 F a=min(up((t-start)/.12),sat((end-t)/.09));
 string caption=lines[j].second;
 int p=caption.find('~');string l1=caption.substr(0,p),l2=p>=0?caption.substr(p+1):"";
 wash(837,1120,voidc,voidc,0,.91);
 F y=1015+(1-a)*6;
 F fs=48;
 for(auto s:{l1,l2})if(!s.empty()){
  int w=dev(s,340,0,fs,0,0,0,0,true);if(w>607)fs*=602.f/w;
 }
 dev(l1,345,y-(l2==""?0:29),fs,l2!=""?light:(j==20||j==0?gold:light),.5,a,5);
 if(l2!="")dev(l2,345,y+34,fs,gold,.5,a,5);
}
void Frame::draw(){
 auto prog=[this](F a,F b){return sat((t-a)/(b-a));};
 auto date=[&](string word,F u){
   F a=up(u*5);
   glow(voidc,326,250,388,.93,.34);
   dev(word,360,246+(1-a)*16,49,paper,.5,a,3);
   pen(gold,3,{360-98*a,298,360+98*a,298},a);
 };
 auto capture=[&](F x,F y,F z,F r=0){in(360,640,r,z);cairo_translate(c,-x,-y);};
 if(t<2.61){
  F u=prog(0,2.61);space(.78);
  glow(gold,-10,521,424,.33);
  in(363+40*(1-u),537+48*u,-.42+.19*u,1.045+1.14*(1-up(u)));
  probe(sin(t*.66),.43+.38*sin(6*t));out();
  sparkle(123,291,27,.65,paper);
  latin("VOYAGER  1",360,214,55,paper,6,.5,ramp(.4,1.5,t),true);
 }else if(t<5.74){
  F u=prog(2.61,5.74);
  space(1.1,3);
  in(426-54*u,761-24*u,-.38-.08*u,.80-.19*u);
  for(int j=0;j<5;j++){
   F z=fract(1.7*u+j*.2);
   ring(gold,0,-203,z*1056+28,3.4,.74*(1-z),-2.31,-.86);
   ring(paper,0,-203,z*1056+39,1,.33*(1-z),-2.31,-.86);
  }
  probe(.41,.6+.37*sinf(17*t));out();
 }else if(t<7.44){
  F u=prog(5.74,7.44);capture(362,605,1.13+.09*u);dsn(u,false);out();
 }else if(t<9.76){
  F u=prog(7.44,9.76);engineer(u,false,false);
 }else if(t<12.1){
  F u=prog(9.76,12.1);dsn(u,true);date("नवंबर २०२३",u);
 }else if(t<13.84){
  F u=prog(12.1,13.84);capture(350+10*u,551+45*u,1.085-.065*u);control(u,false);out();
 }else if(t<15.83){
  F u=prog(13.84,15.83);space(.53,1.1);
  in(354+9*u,710,-.29+.22*u,1.37-.16*u);
  for(int j=0;j<4;j++){
    F a=fract(.25*j+u*1.3);ring(teal,0,-211,74+627*(1-a),3.4,a*.8,-2.51,-.52);
  }
  probe(.7,.5+.46*sin(13*t));out();
 }else if(t<17.55){
  F u=prog(15.83,17.55);engineer(u,false,true);
 }else if(t<20.23){
  F u=prog(17.55,20.23);wash(0,1182,0x18373d,0x050814);
  in(360+27*sin(2*u),570,-.075+.127*u,1.19+u*.34);console(u,false);out();
  glow(coral,360,505,346,.18+.045*sin(t*28));
  for(int j=0;j<12;j++){
   F y=1300*fract(j*.39+t*1.85);
   if(sin(t*32)>.64)box(j%3?0xa5b7ab:0xfb3d34,0,y,720,2+rnd(j*678)*23,.18);
  }
 }else if(t<23.52){
  chip(prog(20.23,23.52),true);
 }else if(t<25.35){
  F u=prog(23.52,25.35);space(.82,1.4);
  in(362,592,-.68-.06*u,.22+.52*(1-up(u)));probe(-.42,.5);out();
 }else if(t<29.51){
  route(prog(25.35,29.51),false);
 }else if(t<32.38){
  F u=prog(29.51,32.38);engineer(u,true,false);
 }else if(t<34.04){
  F u=prog(32.38,34.04);capture(365,582,1.58-.49*u,.18*u);chip(.55+u*.39,true);out();
 }else if(t<43.98){
  F u=prog(34.04,43.98);
  wash(0,1180,0x162e39,0x061321);
  if(t>=35.41&&t<38.52)capture(365+45*sin(4*u),636,1.26+u*.08);
  else capture(365,605,1.07+.05*sin(5*u));
  memory(u);out();
 }else if(t<45.17){
  F u=prog(43.98,45.17);dsn(.3+.34*u,true);date("१८ अप्रैल २०२४",u);
 }else if(t<47.0){
  F u=prog(45.17,47);keys(u);
 }else if(t<52.86){
  route(prog(47,52.86),true);
 }else if(t<54.36){
  F u=prog(52.86,54.36);engineer(u,false,true);date("२० अप्रैल २०२४",u);
 }else if(t<55.62){
  F u=prog(54.36,55.62);wash(0,1200,0x214242,0x1a2c31);in(357,562,.031-.05*u,1.31-.24*u);console(u,true);out();glow(teal,334,512,365,.23);
 }else if(t<57.35){
  F u=prog(55.62,57.35);capture(359,632,1.15-.13*u);control(u,true);out();
 }else{
  F u=prog(57.35,60);space(.4,2.7);earth(261,1231-95*u,456+42*u,.58-.06*u);
  in(433+45*u,462-51*u,.39-.18*u,.66-.24*u);probe(.48,.3+.27*sin(7*t));out();
  glow(gold,386,778-112*u,204,.66,.48);sparkle(386,777-113*u,49,.92,paper);
  latin("NASA / JPL    2024",360,1147,15,0xa9b9bd,2,.5,sm(u*5));
 }
 for(int j=0;j<32;j++){
  F x=720*fract(rnd(j*103+1)+.007*sin(t*.72+j)),y=1280*fract(rnd(j*531+58)-t*(.003+.009*rnd(j)));
  circ(paper,x,y,.55+1.4*rnd(j*59),.13+.09*sin(t*2+j));
 }
 for(float tau:{9.76f,20.23f,29.51f,43.98f,54.36f,57.35f}){
  if(abs(t-tau)<.15)box(paper,0,0,720,1280,.22*bell((t-tau)/.053));
 }
 subs();
 // optical edge falloff and fine grain
 cairo_surface_flush(s);
 F fade=1-ramp(59.70,60,t);
 for(int j=0;j<h;j++)for(int i=0;i<w;i++){
  int z=j*w+i;F e=sq((i-.5f*w)/w)+sq((j-.5f*h)/h);
  F a=fade*(1-1.23f*sq(e));
  V v=rgb(d[z]);F grain=(rnd(z+id*13257)-.5)*8;
  d[z]=0xff000000|packed((v+V(grain))*a);
 }
}
int main(int argc,char**argv){
 string rec;ifstream inp("lines");while(getline(inp,rec)){auto k=rec.find('|');lines.push_back({stof(rec.substr(0,k)),rec.substr(k+1,rec.find('|',k+1)-k-1)});}
 plates();int ww=atoi(argv[1]);
 if(string(argv[2])=="render"){
  int a=atoi(argv[3]),b=atoi(argv[4]);double start=omp_get_wtime();
  #pragma omp parallel for schedule(dynamic,1) ordered
  for(int i=a;i<b;i++){Frame f(i,ww);f.draw();
   #pragma omp ordered
   {fwrite(f.d.data(),4,f.w*f.h,stdout);if((i+1)%120==0)fprintf(stderr,"%4d %.1fs\n",i+1,omp_get_wtime()-start);}
  }
 }else{
  #pragma omp parallel for schedule(dynamic,1)
  for(int j=2;j<argc;j++){
   Frame f(int(atof(argv[j])*24+.5),ww);f.draw();ofstream o("frame"+to_string(j-2)+".ppm",ios::binary);o<<"P6\n"<<f.w<<" "<<f.h<<"\n255\n";
   for(auto v:f.d){o.put(v>>16);o.put(v>>8);o.put(v);}
  }
 }
}

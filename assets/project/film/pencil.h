#include "../drawing.h"
extern "C"{
struct Pattern;struct Font;struct Layout;
Pattern*cairo_pattern_create_linear(double,double,double,double);Pattern*cairo_pattern_create_radial(double,double,double,double,double,double);
void cairo_pattern_destroy(Pattern*);void cairo_pattern_add_color_stop_rgba(Pattern*,double,double,double,double,double);void cairo_set_source(C*,Pattern*);void cairo_paint(C*);void cairo_paint_with_alpha(C*,double);void cairo_set_source_surface(C*,S*,double,double);void cairo_surface_mark_dirty(S*);void cairo_new_path(C*);void cairo_mask(C*,Pattern*);void cairo_reset_clip(C*);
Layout*pango_cairo_create_layout(C*);void pango_layout_set_text(Layout*,const char*,int);void pango_cairo_show_layout(C*,Layout*);void pango_cairo_layout_path(C*,Layout*);Font*pango_font_description_from_string(const char*);void pango_font_description_free(Font*);void pango_font_description_set_absolute_size(Font*,double);void pango_layout_set_font_description(Layout*,Font*);void pango_layout_get_pixel_size(Layout*,int*,int*);void g_object_unref(void*);
}
using K=unsigned;
V rgb(K k){return V((k>>16)&255,(k>>8)&255,k&255);}
K packed(V v){return int(clamp(v.x+.5f,.0f,255.f))*65536+int(clamp(v.y+.5f,.0f,255.f))*256+int(clamp(v.z+.5f,.0f,255.f));}
K blend(K a,K b,F u){return packed(mix(rgb(a),rgb(b),sat(u)));}
const K ink=0x0a1020,voidc=0x050c17,gold=0xffbc60,paper=0xffefd1,light=0xfffaf1,teal=0x6feae1,coral=0xff6349,slate=0x344f66;
inline F noise(F a,F b){
 int x=floorf(a),y=floorf(b),i=x+y*382417;F u=sm(a-x),v=sm(b-y);
 return (rnd(i)*(1-u)+rnd(i+1)*u)*(1-v)+(rnd(i+382417)*(1-u)+rnd(i+382418)*u)*v;}
inline F clouds(F x,F y){return .45*noise(x,y)+.28*noise(x*2.3,y*2.3)+.14*noise(x*5.7,y*5.7)+.075*noise(x*12,y*12)+.04*noise(x*27,y*27)+.015*noise(x*68,y*68);}
struct Pen:Canvas{
 Pen(int w,int h):Canvas(w,h){cairo_set_line_cap(c,1);cairo_set_line_join(c,1);}
 void in(F x=0,F y=0,F r=0,F scale=1,F sy=0){cairo_save(c);cairo_translate(c,x,y);if(r)cairo_rotate(c,r);if(!sy)sy=scale;cairo_scale(c,scale,sy);}
 void out(){cairo_restore(c);}
 void color(K k,F a=1){set(rgb(k),a);}
 void finish(K k,F a=1,K sk=ink,F sw=0){color(k,a);if(!sw)cairo_fill(c);else{cairo_fill_preserve(c);color(sk,a);stroke(sw);}}
 void path(initializer_list<double> l){auto p=l.begin();mv(p[0],p[1]);for(p+=2;p<l.end();p+=2)ln(p[0],p[1]);}
 void poly(K k,initializer_list<double> l,F a=1,F sw=0,K sk=ink){path(l);cairo_close_path(c);finish(k,a,sk,sw);}
 void pen(K k,F w,initializer_list<double> l,F a=1){path(l);color(k,a);stroke(w);}
 void curve(F a,F b,F d,F e,F f,F g){cairo_curve_to(c,a,b,d,e,f,g);}
 void bez(K k,F w,initializer_list<double> l,F a=1){auto p=l.begin();mv(p[0],p[1]);for(p+=2;p<l.end();p+=6)curve(p[0],p[1],p[2],p[3],p[4],p[5]);color(k,a);stroke(w);}
 void box(K k,F x,F y,F w,F h,F a=1,F r=0,F b=0,K bk=ink){cairo_new_path(c);if(!r){cairo_rectangle(c,x,y,w,h);}else{
 cairo_arc(c,x+w-r,y+r,r,-pi*.5,0);cairo_arc(c,x+w-r,y+h-r,r,0,pi*.5);cairo_arc(c,x+r,y+h-r,r,pi*.5,pi);cairo_arc(c,x+r,y+r,r,pi,pi*1.5);cairo_close_path(c);}finish(k,a,bk,b);}
 void ellipse(F x,F y,F rx,F ry){cairo_new_path(c);in(x,y,0,rx,ry);cairo_arc(c,0,0,1,0,twopi);out();}
 void el(K k,F x,F y,F rx,F ry,F a=1,F b=0,K sk=ink){ellipse(x,y,rx,ry);finish(k,a,sk,b);}
 void circ(K k,F x,F y,F r,F a=1){el(k,x,y,r,r,a);}
 void ring(K k,F x,F y,F r,F wd,F a=1,F st=0,F en=twopi){color(k,a);arc(x,y,r,st,en,wd);}
 void clip(F x,F y,F w,F h){cairo_rectangle(c,x,y,w,h);cairo_clip(c);}
 void stop(Pattern*p,F u,K k,F a){V v=rgb(k);cairo_pattern_add_color_stop_rgba(p,u,v.x/255.,v.y/255.,v.z/255.,a);}
 void grad(F x,F y,F X,F Y,K k,K e,F a=1,F b=1){auto p=cairo_pattern_create_linear(x,y,X,Y);stop(p,0,k,a);stop(p,1,e,b);cairo_set_source(c,p);cairo_pattern_destroy(p);}
 void wash(F y,F Y,K k,K e,F a=1,F b=1){grad(0,y,0,Y,k,e,a,b);cairo_paint(c);}
 void glow(K k,F x,F y,F r,F a=.5,F stretch=1){
  in(x,y,0,1,stretch);auto p=cairo_pattern_create_radial(0,0,0,0,0,r);stop(p,0,k,a);stop(p,.32,k,a*.51);stop(p,.71,k,a*.105);stop(p,1,k,0);
  cairo_set_source(c,p);cairo_rectangle(c,-r,-r,r*2,r*2);cairo_fill(c);cairo_pattern_destroy(p);out();
 }
 void latin(string s,F x,F y,F size,K k,F sp=0,F align=.5,F a=1,bool bold=false){font(bold?"Barlow Condensed":"DM Mono",size,bold);color(k,a);text(s,x,y,sp,align);cairo_new_path(c);}
 int dev(string s,F x,F y,F size,K k,F align=.5,F alpha=1,F edge=0,bool only=false){
 auto layout=pango_cairo_create_layout(c);auto fd=pango_font_description_from_string("Noto Sans Devanagari Bold");pango_font_description_set_absolute_size(fd,size*1024);
 pango_layout_set_font_description(layout,fd);pango_layout_set_text(layout,s.c_str(),-1);int wi,he;pango_layout_get_pixel_size(layout,&wi,&he);
 if(!only){mv(round(x-wi*align),round(y-he*.5));color(k,alpha);
 if(edge){pango_cairo_layout_path(c,layout);cairo_save(c);color(0x030914,.84f*alpha);cairo_set_line_width(c,edge);extern void pstroke(C*);pstroke(c);out();cairo_fill(c);}else pango_cairo_show_layout(c,layout);}
 pango_font_description_free(fd);g_object_unref(layout);cairo_new_path(c);return wi;
 }
};
extern "C" void cairo_stroke_preserve(C*);
void pstroke(C*c){cairo_stroke_preserve(c);}
vector<pair<float,string>> lines;
unique_ptr<Pen> galaxy,planet;
void plates(){
 galaxy=make_unique<Pen>(2060,2520);planet=make_unique<Pen>(1450,1450);
 #pragma omp parallel for
 for(int y=0;y<2520;y++)for(int x=0;x<2060;x++){
  F xx=x*.5,yy=y*.5;
  F q=clouds(xx*.003+88,yy*.004+32),f=clouds(xx*.012+23,yy*.012+82),s=clouds(xx*.002+13,yy*.0038+47);
  F r=yy+xx*.73-982+220*(q-.5)+60*sinf(xx*.007);
  F a=bell(r/222),b=bell((r+55)/115),d=bell((r+13)/45);
  V col=V(4,10,22)+V(5,13,23)*q+V(18,58,82)*a*sq(q*1.65f)+V(125,86,62)*b*sq(f*1.45f)*s+V(135,145,128)*(d*sq(s*1.7)*sq(f*1.6)*.58);
  col*=1-.81*bell((r-31-66*f)/30)*(.7+.25*q);
  galaxy->d[y*2060+x]=0xff000000|packed(col+V((rnd(y*1935+x)-.5)*11));
 }
 #pragma omp parallel for
 for(int y=0;y<1450;y++)for(int x=0;x<1450;x++){
  F u=(x-725)/720.f,v=(y-725)/720.f,r=sqrtf(u*u+v*v);if(r>1)continue;
  F z=sqrtf(1-r*r),lx=atan2f(u,z),ly=asinf(v);
  F n=clouds(lx*3.95+2,ly*3.95+9),land=ramp(.51,.532,n);
  F storm=clouds(lx*7+.66*sinf(ly*13),ly*11+.41*sinf(lx*10)+32);
  F sun=ramp(-.31,.55,-.52*u-.82*v-.68*z);
  V col=mix(V(11,58,96),V(105,131,108)*(.57+sq(n)),land);
  col=mix(col,V(223,232,218),ramp(.48,.76,storm)*.96);
  col=mix(V(5,15,32)+V(9,36,49)*storm*land,col,sun);
  col+=V(250,153,53)*land*(1-sun)*ramp(.68,.80,clouds(lx*28,ly*38))*ramp(.77,.99,rnd(x+y*7881));
  col+=V(50,140,208)*powf(r,12)*(.2+.8*sun)+V(175,232,241)*powf(r,150)*(.4+.6*sun);
  planet->d[y*1450+x]=0xff000000|packed(col);
 }
 cairo_surface_mark_dirty(galaxy->s);cairo_surface_mark_dirty(planet->s);
}
struct Frame:Pen{
 F t;int id;F sc;
 Frame(int f,int ww):Pen(ww,ww*16/9),t(f/24.f),id(f),sc(ww/720.f){cairo_scale(c,sc,sc);}
 void sparkle(F x,F y,F r,F a,K k){
  glow(k,x,y,r*3.4,.24*a);glow(k,x,y,r*.9,.34*a);circ(k,x,y,r*.13,a);
  poly(k,{x-r,y,x-r*.1,y-.085*r,x,y-r*1.3,x+.1*r,y-.085*r,x+r,y,x+.1*r,y+.085*r,x,y+1.3*r,x-.1*r,y+.085*r},.8*a);
 }
 void space(F speed=1,F offset=0){
  box(ink,-300,-300,1400,2000);
  in(-74-50*sin(.035*t+offset),-201+58*sin(.085*t+offset),0,.704);cairo_set_source_surface(c,galaxy->s,0,0);cairo_paint(c);out();
  for(int j=1;j<1150;j++){
   F b=rnd(j*37),d=.21+sq(b)*1.18;
   F x=-14+748*fract(rnd(j*811)-t*d*.005*speed+.16*offset),y=-22+1324*fract(rnd(j*151)+t*.0019*d+.43*offset);
   F a=(.45+.38*b)*(.74+.25*sinf(1.7*t+j));
   K col=j%6==0?0xffc889:j%4==0?0x9fdbfb:light;
   if(j%112==0)sparkle(x,y,4+7*b,a,col);else circ(col,x,y,d,a);
  }
 }
 void earth(F x,F y,F radius,F rot){
  glow(0x3fbaf7,x,y,radius*1.52,.62);in(x,y,rot,radius/720);
  cairo_set_source_surface(c,planet->s,-725,-725);cairo_paint(c);out();ring(0xa0ecff,x,y,radius,1.8,.48);
 }
 void probe(F ang,F flash=0);
 void dsn(F u,bool dusk);
 void control(F u,bool ok);
 void engineer(F u,bool smile,bool close);
 void chip(F u,bool broken);
 void console(F u,bool ok);
 void route(F u,bool delay);
 void keys(F u);
 void memory(F u);
 void draw();void subs();
};

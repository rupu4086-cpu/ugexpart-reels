#include <bits/stdc++.h>
#include <omp.h>
using namespace std;
extern "C" {
struct C;struct S;struct extents {double xb,yb,w,h,xa,ya;};
S* cairo_image_surface_create_for_data(unsigned char*,int,int,int,int);
C* cairo_create(S*); void cairo_destroy(C*);void cairo_surface_destroy(S*);void cairo_surface_flush(S*);void cairo_save(C*);void cairo_restore(C*);
void cairo_set_source_rgba(C*,double,double,double,double);void cairo_scale(C*,double,double); void cairo_translate(C*,double,double);void cairo_rotate(C*,double);void cairo_rectangle(C*,double,double,double,double);void cairo_clip(C*);void cairo_move_to(C*,double,double);void cairo_line_to(C*,double,double);void cairo_curve_to(C*,double,double,double,double,double,double);void cairo_set_line_cap(C*,int);void cairo_set_line_join(C*,int);void cairo_close_path(C*);void cairo_stroke(C*);void cairo_set_line_width(C*,double);void cairo_fill(C*);void cairo_fill_preserve(C*);void cairo_arc(C*,double,double,double,double,double);
void cairo_select_font_face(C*,const char*,int,int);void cairo_set_font_size(C*,double);void cairo_text_extents(C*,const char*,extents*);void cairo_text_path(C*,const char*);void cairo_show_text(C*,const char*);
}
using F=float;
const F pi=M_PI,twopi=2*pi;
inline F sat(F x){return max(0.f,min(1.f,x));}
inline F sq(F x){return x*x;}
inline F sm(F x){x=sat(x);return x*x*(3-2*x);}
inline F ramp(F a,F b,F x){return sm((x-a)/(b-a));}
inline F up(F x){x=1-sat(x);return 1-x*x*x*x;}
inline F down(F x){x=sat(x);return x*x*x*x;}
inline F bell(F x){x=x*x;return 1/(1+x*(1+.6f*x));}
inline F fract(F x){return x-floorf(x);}
inline unsigned hashit(unsigned x){x^=x>>16;x*=0x7feb352d;x^=x>>15;x*=0x846ca68b;x^=x>>16;return x;}
inline F rnd(int n){return F(hashit(n)&0xffffff)/16777216.f;}
struct V{
 F x,y,z;
 V():x(0),y(0),z(0){} V(F a,F b,F c):x(a),y(b),z(c){} V(F a):x(a),y(a),z(a){}
 V operator + (V b)const{return {x+b.x,y+b.y,z+b.z};} V operator - (V b)const{return {x-b.x,y-b.y,z-b.z};}
 V operator * (V b)const{return {x*b.x,y*b.y,z*b.z};} V operator * (F b)const{return {x*b,y*b,z*b};}V operator / (F b)const{return *this*(1/b);} V operator-()const{return {-x,-y,-z};}
 V & operator +=(V b){*this=*this+b;return *this;} V&operator *=(F b){*this=*this*b;return *this;}
 F dot(V b)const{return x*b.x+y*b.y+z*b.z;} V cross(V b)const{return {y*b.z-z*b.y,z*b.x-x*b.z,x*b.y-y*b.x};}
 F len()const{return sqrtf(dot(*this));} V unit()const{return *this*(1/sqrtf(dot(*this)+1.e-12f));}
 V rotX(F a)const{return {x,cosf(a)*y-sinf(a)*z,sinf(a)*y+cosf(a)*z};}
 V rotY(F a)const{return {cosf(a)*x+sinf(a)*z,y,cosf(a)*z-sinf(a)*x};}
 V rotZ(F a)const{return {cosf(a)*x-sinf(a)*y,sinf(a)*x+cosf(a)*y,z};}
};
V mix(V a,V b,F u){return a+(b-a)*u;}
struct Mat{
 V x,y,z,p;
 Mat(F a=0,F b=0,F c=0,V pos={},F s=1){x=V(s,0,0).rotX(a).rotY(b).rotZ(c);y=V(0,s,0).rotX(a).rotY(b).rotZ(c);z=V(0,0,s).rotX(a).rotY(b).rotZ(c);p=pos;}
 V dir(V a)const{return x*a.x+y*a.y+z*a.z;}
 V operator*(V a)const{return p+dir(a);}
 Mat operator*(Mat a)const{Mat b;b.x=dir(a.x);b.y=dir(a.y);b.z=dir(a.z);b.p=*this*a.p;return b;}
};
struct Canvas{
 int w,h;vector<unsigned> d;S*s;C*c;
 Canvas(int w,int h):w(w),h(h),d(w*h){s=cairo_image_surface_create_for_data((unsigned char*)d.data(),0,w,h,w*4);c=cairo_create(s);cairo_set_line_join(c,1);}
 ~Canvas(){cairo_destroy(c);cairo_surface_destroy(s);}
 void set(V col,F a=1){cairo_set_source_rgba(c,col.x/255.,col.y/255.,col.z/255.,a);}
 void mv(F x,F y){cairo_move_to(c,x,y);}void ln(F x,F y){cairo_line_to(c,x,y);}
 void stroke(F width){cairo_set_line_width(c,width);cairo_stroke(c);}
 void line(F x,F y,F X,F Y,F width){mv(x,y);ln(X,Y);stroke(width);}
 void rect(F x,F y,F a,F b){cairo_rectangle(c,x,y,a,b);cairo_fill(c);}
 void arc(F x,F y,F r,F a,F b,F width){cairo_arc(c,x,y,r,a,b);stroke(width);}
 void dot(F x,F y,F r){cairo_arc(c,x,y,r,0,twopi);cairo_fill(c);}
 void font(string family,F size,bool bold=false){cairo_select_font_face(c,family.c_str(),0,bold);cairo_set_font_size(c,size);}
 extents ex(string s){extents e;cairo_text_extents(c,s.c_str(),&e);return e;}
 void text(string s,F x,F y,F tracking=0,F align=.5,F thick=0){
  F w=-tracking;for(auto i:s)w+=ex(string(1,i)).xa+tracking;x-=w*align;
  for(auto i:s){string a(1,i);mv(x,y);if(thick){cairo_text_path(c,a.c_str());cairo_fill_preserve(c);stroke(thick);}else cairo_show_text(c,a.c_str());x+=ex(a).xa+tracking;}
 }
};
const V ice(233,247,255),cyan(59,219,255),blue(16,85,255),pale(139,175,223),aqua(45,157,255);

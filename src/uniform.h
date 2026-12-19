#ifdef __METAL_VERSION__
#define F4 float4
#else
#define F4 Vec4
#endif
struct View{
 F4 p,r,u,f; // p.w near clip or width, r.w tan, u.w tanY, f.w projection type
};
struct Uniform{
 View view,eye,prev,next,shadow[3],top,car;
 F4 sun; // .w = angle
 F4 resolution; // w h 1/w 1/h
 F4 settings; // t speed distance bank
 F4 sample; // shift x & y (NDC), #sample, #total
 F4 options; // quality, ambient strength, h fog, shutter mode
 F4 anim; // z lake, time fraction, bloom, exposure
};
struct Surf{F4 a,b;};
#undef F4

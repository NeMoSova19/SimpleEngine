uniform sampler2D texture;
uniform bool hasTexture;
uniform vec4 mask;
uniform bool useMask;
uniform float u_time;
uniform float u_size;

//#define M_PI 3.14159265358979323846
//
//float rand(vec2 co){return fract(sin(dot(co.xy ,vec2(12.9898,78.233))) * 43758.5453);}
//float rand (vec2 co, float l) {return rand(vec2(rand(co), l));}
//float rand (vec2 co, float l, float t) {return rand(vec2(rand(co, l), t));}
//
//float perlin(vec2 p, float dim, float time) {
//	vec2 pos = floor(p);
//	vec2 posx = pos + vec2(1.0, 0.0);
//	vec2 posy = pos + vec2(0.0, 1.0);
//	vec2 posxy = pos + vec2(1.0);
//	
//	float c = rand(pos, dim, time);
//	float cx = rand(posx, dim, time);
//	float cy = rand(posy, dim, time);
//	float cxy = rand(posxy, dim, time);
//	
//	vec2 d = fract(p);
//	d = -0.500 * cos(d * M_PI) + 0.500;
//	
//	float ccx = mix(c, cx, d.x);
//	float cycxy = mix(cy, cxy, d.x);
//	float center = mix(ccx, cycxy, d.y);
//	
//	return center * 2.0 - 1.0;
//}

vec2 mod289(vec2 x) {
  return x - floor(x * (1.0 / 289.0)) * 289.0;
}

vec4 mod289(vec4 x) {
  return x - floor(x * (1.0 / 289.0)) * 289.0;
}

// Modulo 7 without a division
vec4 mod7(vec4 x) {
  return x - floor(x * (1.0 / 7.0)) * 7.0;
}

// Permutation polynomial: (34x^2 + 6x) mod 289
vec4 permute(vec4 x) {
  return mod289((34.0 * x + 10.0) * x);
}

#define K 0.142857142857 // 1/7
#define K2 0.0714285714285 // 
#define jitter 0.8 // jitter 1

vec2 cellular(vec2 P) {
	vec2 Pi = mod289(floor(P));
 	vec2 Pf = fract(P);
	vec4 Pfx = Pf.x + vec4(-0.5, -1.5, -0.5, -1.5);
	vec4 Pfy = Pf.y + vec4(-0.5, -0.5, -1.5, -1.5);
	vec4 p = permute(Pi.x + vec4(0.0, 1.0, 0.0, 1.0));
	p = permute(p + Pi.y + vec4(0.0, 0.0, 1.0, 1.0));
	vec4 ox = mod7(p)*K+K2;
	vec4 oy = mod7(floor(p*K))*K+K2;
	vec4 dx = Pfx + jitter*ox;
	vec4 dy = Pfy + jitter*oy;
	vec4 d = dx * dx + dy * dy; // d11, d12, d21 and d22, squared
	// Sort out the two smallest distances

	// Do it right and find both F1 and F2
	d.xy = (d.x < d.y) ? d.xy : d.yx; // Swap if smaller
	d.xz = (d.x < d.z) ? d.xz : d.zx;
	d.xw = (d.x < d.w) ? d.xw : d.wx;
	d.y = min(d.y, d.z);
	d.y = min(d.y, d.w);
	return sqrt(d.xy);
}

float color(vec2 xy) { return cellular(xy).y * 2.0 - 1.0; }


void main()
{
	if(useMask){
		if((gl_FragCoord.y < mask.y-mask.w) || 
		(gl_FragCoord.y > mask.y) || 
		(gl_FragCoord.x < mask.x) ||
		(gl_FragCoord.x > mask.x+mask.z))
		{
			discard;
		}
	}
	
	vec2 st = gl_FragCoord.xy/u_size;
	
	float a = color(st);
	
	gl_FragColor = gl_Color * vec4(1,1,1,a);
}
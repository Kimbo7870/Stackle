#version 330

in vec2 fragTexCoord;
in vec4 fragColor;
out vec4 finalColor;

uniform float uTime;
uniform vec2  uResolution;
uniform float uAlpha;
uniform vec3  uTint;

// NEW: seconds per simulated "frame" (e.g., 1.0/24.0)
uniform float uStep;

float hash(vec2 p){ return fract(sin(dot(p, vec2(127.1,311.7))) * 43758.5453123); }

float noise(vec2 p){
    vec2 i = floor(p);
    vec2 f = fract(p);
    float a = hash(i);
    float b = hash(i+vec2(1.0,0.0));
    float c = hash(i+vec2(0.0,1.0));
    float d = hash(i+vec2(1.0,1.0));
    vec2 u = f*f*(3.0-2.0*f);
    return mix(mix(a,b,u.x), mix(c,d,u.x), u.y);
}

float fbm(vec2 p){
    float v = 0.0;
    float a = 0.5;
    for (int i=0; i<5; i++){
        v += a * noise(p);
        p *= 2.0;
        a *= 0.55;
    }
    return v;
}

void main(){
    vec2 uv = gl_FragCoord.xy / uResolution;
    vec2 p  = uv * uResolution / min(uResolution.x, uResolution.y);

    // Quantize time to reduce visual frame rate
    float stepSec = max(uStep, 1.0/60.0);
    float t = floor(uTime / stepSec) * stepSec;

    float speed = 0.035;
    p.x += speed * t;                 // left→right only (no diagonal)

    vec2 a1 = vec2(p.x*0.35, p.y*1.60);
    vec2 a2 = vec2(p.x*0.20, p.y*0.90);

    float n1 = fbm(a1);
    float n2 = fbm(a2 + 11.0);
    float base = 0.65*n1 + 0.35*n2;

    float fog = smoothstep(0.20, 0.92, base);

    float density = 1.25;
    float alpha = clamp(fog * density, 0.0, 1.0) * uAlpha;

    finalColor = vec4(uTint, alpha) * fragColor;
}

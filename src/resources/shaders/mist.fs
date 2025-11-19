#version 330

in vec2 fragTexCoord;
in vec4 fragColor;
out vec4 finalColor;

uniform float uTime;
uniform vec2  uResolution;
uniform float uAlpha;
uniform vec3  uTint;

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

    float n1 = fbm(p * 1.20 + vec2( 0.030*uTime,  0.000*uTime));
    float n2 = fbm(p * 0.60 + vec2(-0.010*uTime,  0.020*uTime));

    float fog = smoothstep(0.25, 0.75, n1*0.6 + n2*0.5);

    float heightMask = 1.0;
    float edgeMask   = 1.0;

    float alpha = fog * heightMask * edgeMask * uAlpha;

    finalColor = vec4(uTint, alpha) * fragColor;
}

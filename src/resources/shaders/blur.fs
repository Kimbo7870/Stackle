#version 330

in vec2 fragTexCoord;
in vec4 fragColor;

uniform sampler2D texture0;
uniform vec2 viewSize;
uniform int horizontal;

out vec4 finalColor;

// Increased blur radius by taking more samples
const int blurRadius = 14; // From 4 to 7

void main()
{
    vec2 texelSize = 1.0/viewSize;
    vec3 result = vec3(0.0);
    float totalWeight = 0.0;

    if (horizontal == 1)
    {
        for (int i = -blurRadius; i <= blurRadius; i++)
        {
            float weight = 1.0 - abs(float(i)) / float(blurRadius);
            result += texture(texture0, fragTexCoord + vec2(texelSize.x * i, 0.0)).rgb * weight;
            totalWeight += weight;
        }
    }
    else
    {
        for (int i = -blurRadius; i <= blurRadius; i++)
        {
            float weight = 1.0 - abs(float(i)) / float(blurRadius);
            result += texture(texture0, fragTexCoord + vec2(0.0, texelSize.y * i)).rgb * weight;
            totalWeight += weight;
        }
    }

    finalColor = vec4(result / totalWeight, 1.0);
}
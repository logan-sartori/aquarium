#version 330

in vec3 fragNormal;
in vec3 fragPos;
in vec2 fragTexCoord;

uniform sampler2D texture0;

uniform vec3 viewPos;

/* Key light */
uniform vec3 lightDir0;
uniform vec3 lightColor0;
uniform float lightIntensity0;

/* Fill light */
uniform vec3 lightDir1;
uniform vec3 lightColor1;
uniform float lightIntensity1;

/* Ambient */
uniform float ambient;

out vec4 finalColor;

void main()
{
    vec3 N = normalize(fragNormal);
    vec3 V = normalize(viewPos - fragPos);

    vec3 color = texture(texture0, fragTexCoord).rgb;

    float d0 = max(dot(N, -lightDir0), 0.0);
    float d1 = max(dot(N, -lightDir1), 0.0);

    vec3 lighting =
        color * (
            ambient +
            d0 * lightColor0 * lightIntensity0 +
            d1 * lightColor1 * lightIntensity1
        );

    finalColor = vec4(lighting, 1.0);
}


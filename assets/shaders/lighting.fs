#version 330

in vec3 fragPosition;
in vec2 fragTexCoord;
in vec4 fragColor;
in vec3 fragNormal;

uniform sampler2D texture0;
uniform vec4 colDiffuse;

//Linterna del jugador
uniform int linternaActiva;
uniform vec3 linternaPos;
uniform vec3 linternaDir;
uniform vec4 linternaColor;

//Faros del carro
uniform int carroActivo;
uniform vec3 faroIzqPos;
uniform vec3 faroDerPos;
uniform vec3 carroDir;
uniform vec4 carroColor;
uniform float faroRadio;
uniform float faroInicio;

//Penumbra base del bosque
uniform vec4 ambient;

out vec4 finalColor;

vec3 CalcularFaro(vec3 posFaro, vec3 dirFaro, vec3 normal)
{
    vec3 toFrag = fragPosition - posFaro;
    float dist = length(toFrag);
    float alcanceCarro = 14.0;

    if(dist >= alcanceCarro || dist < 0.001)
        return vec3(0.0);

    vec3 dirN = normalize(dirFaro);
    vec3 dirToFrag = toFrag / dist;

    //Profundidad sobre el eje del faro y distancia lateral al eje
    float t = dot(toFrag, dirN);
    if(t <= 0.0)
        return vec3(0.0);
    float lateral = length(toFrag - dirN * t);

    float abre = max(t - faroInicio, 0.0);
    float radioInterior = faroRadio * 0.7 + abre * 0.363;
    float radioExterior = faroRadio       + abre * 0.698;
    float intensidadCono = 1.0 - smoothstep(radioInterior, radioExterior, lateral);

    float factorDist = clamp(1.0 - (dist / alcanceCarro), 0.0, 1.0);
    float atenuacion = factorDist * factorDist;

    float diff = max(dot(normal, -dirToFrag), 0.40);
    return carroColor.rgb * diff * intensidadCono * atenuacion * 3.8;
}

void main()
{
    vec4 texelColor = texture(texture0, fragTexCoord);
    vec3 normal = normalize(fragNormal);
    vec3 luzAcumulada = vec3(0.0);

    //Linterna
    if(linternaActiva == 1)
    {
        vec3 toFrag = fragPosition - linternaPos;
        float dist = length(toFrag);
        float alcanceMax = 8.0;

        if(dist < alcanceMax && dist > 0.001)
        {
            vec3 dirToFrag = toFrag / dist;
            float theta = dot(dirToFrag, normalize(linternaDir));

            float corteInterior = 0.978;
            float corteExterior = 0.955;
            float intensidadCono = smoothstep(0.94, 0.985, theta);

            float factorDist = clamp(1.0 - (dist / alcanceMax), 0.0, 1.0);
            float atenuacion = factorDist * factorDist;

            float diff = max(dot(normal, -dirToFrag), 0.45);
            luzAcumulada += linternaColor.rgb * diff * intensidadCono * atenuacion * 6.0;
        }
    }

    //Faros del carro
    if(carroActivo == 1)
    {
        luzAcumulada += CalcularFaro(faroIzqPos, carroDir, normal);
        luzAcumulada += CalcularFaro(faroDerPos, carroDir, normal);
    }

    vec4 baseColor = texelColor * colDiffuse * fragColor;
    vec3 resultado = baseColor.rgb * (ambient.rgb + luzAcumulada);

    finalColor = vec4(resultado, baseColor.a);
}
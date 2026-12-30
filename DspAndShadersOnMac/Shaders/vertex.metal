#include "sharedShader.metal"

inline float4 vertexSine(float2 uv, float2 position)
{
    const float amplitude = 0.3;
    position.y += amplitude * sin(2.0 * M_PI_F * uv.x);
    return float4(position, 0.0, 1.0);
}


vertex RasterizerData vertexMain(uint vertexID [[ vertex_id ]],
                                constant game_vertex *vertexArray [[ buffer(0) ]],
                                constant Uniforms &uniforms [[buffer(11)]])
{
    RasterizerData out;


    float2 pixelSpacePosition = vertexArray[vertexID].position.xy;
    float2 uv                 = vertexArray[vertexID].uv;
        
    float normalizedPositionX = (pixelSpacePosition.x / (GLOBAL_WIDTH / 2.0)) - 1.0;
    float normalizedPositionY = (pixelSpacePosition.y / (GLOBAL_HEIGHT / 2.0)) - 1.0;

    float2 normalized = float2(normalizedPositionX, normalizedPositionY);
    

    switch (uniforms.materialId)
    {
        case MAT_SINE:
                out.position = vertexSine(uv, normalized);
                break;

        case MAT_BOTTOM_LEFT:
        case BUTTON:
        case MAT_GRID:

        default:
            out.position = float4(normalized,
                                  0.0,
                                  1.0);
            break;
    }

    out.color    = vertexArray[vertexID].color;
    
    //UV is a coordinate system for the shape being rendered
    out.uv       = vertexArray[vertexID].uv;

    
    return out;
}






struct PSInput
{
	float3 localPos : TEXCOORD0;
};

struct PSOutput
{
	float4 Color : SV_Target0;
};

// Triangle vertices in local space (XY only, must match your actual triangle)
static const float2 vA = float2( 0.0,  1.0); // -> Red
static const float2 vB = float2(-1.0, -1.0); // -> Green
static const float2 vC = float2( 1.0, -1.0); // -> Blue

// Compute barycentric coordinates of point P w.r.t. triangle ABC
float3 barycentric(float2 p, float2 a, float2 b, float2 c)
{
    float2 v0 = b - a;
    float2 v1 = c - a;
    float2 v2 = p - a;

    float d00 = dot(v0, v0);
    float d01 = dot(v0, v1);
    float d11 = dot(v1, v1);
    float d20 = dot(v2, v0);
    float d21 = dot(v2, v1);
    float denom = d00 * d11 - d01 * d01;

    float v = (d11 * d20 - d01 * d21) / denom;
    float w = (d00 * d21 - d01 * d20) / denom;
    float u = 1.0 - v - w;

    return float3(u, v, w); // weights for A, B, C
}


PSOutput main(PSInput input)
{
	PSOutput output;
	// 1
	//float3 color = (input.localPos + 1.0) * 0.5;
	//output.Color = float4(color, 1.0f);
	// 2
	//float3 bary = barycentric(input.localPos.xy, vA, vB, vC);
    //float3 colorA = float3(1, 0, 0); // Red
    //float3 colorB = float3(0, 1, 0); // Green
    //float3 colorC = float3(0, 0, 1); // Blue
    //float3 color = bary.x * colorA + bary.y * colorB + bary.z * colorC;
	//output.Color = float4(color, 1.0f);
	// 3
	// Centroid of barycentric coords is (1/3,1/3,1/3).
    // Remap so centroid -> 0.5, and a pure vertex weight (1,0,0) -> (1,0,0) after clamping.
	float3 bary = barycentric(input.localPos.xy, vA, vB, vC);
    float3 color = 0.5 + (bary - (1.0/3.0)) * 1.5;
    color = saturate(color);

	output.Color = float4(color, 1.0f);

	return output;
}
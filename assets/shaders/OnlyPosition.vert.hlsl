struct VSInput
{
	float3 Position : POSITION;
};

struct VSOutput
{
	float4 Position : SV_Position;
	float3 localPos : TEXCOORD0;
};

VSOutput main(VSInput input)
{
	VSOutput output;
	output.Position = float4(input.Position, 1.0f);
	output.localPos = float3(input.Position);
	return output;
}


struct PSInput
{
};

struct PSOutput
{
	float4 Color : SV_Target0;
};

PSOutput main(PSInput input) 
{
	PSOutput output;
	output.Color = float4(1.0f, 0.0f, 0.0f, 1.0f);

	return output;
}
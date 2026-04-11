#include "Engine/Renderer/DefaultShader.hpp"

const char* defaultShaderSource = R"(
	float RangeMap(
		float originVal, 
		float inputMin, 
		float inputMax, 
		float outputMin, 
		float outputMax)
	{
		return outputMin + (originVal - inputMin) / (inputMax - inputMin)*(outputMax - outputMin);
    }
	
	Texture2D diffuseTexture : register(t0);
	SamplerState diffuseSampler : register(s0);

	cbuffer CameraConstants : register(b2)
	{
		float4x4 WorldToCameraTransform;
		float4x4 CameraToRendererTransform;
		float4x4 RendererToClipTransform;
	};

	cbuffer ModelConstants : register(b3)
	{
		float4x4 ModelToWorldTransform;
		float4 ModelColor;
	};

	struct vs_input_t
	{
		float3 modelSpacePosition : POSITION;
		float4 color : COLOR;
		float2 uv : TEXCOORD;
	};

	struct v2p_t{
		float4 clipSpacePosition : SV_POSITION;
		float4 color : COLOR;
		float2 uv : TEXCOORD;
	};

	struct p_out
	{
		float4 color : SV_Target0;
		float4 normal : SV_Target1;
	};

	v2p_t VertexMain(vs_input_t input){
		float4 modelSpacePosition = float4(input.modelSpacePosition, 1.0);
		float4 worldSpacePosition = mul(ModelToWorldTransform, modelSpacePosition);
		float4 cameraSpacePosition = mul(WorldToCameraTransform, worldSpacePosition);
        float4 rendererSpacePosition = mul(CameraToRendererTransform, cameraSpacePosition);
		float4 clipSpacePosition = mul(RendererToClipTransform, rendererSpacePosition);

		v2p_t v2p;
		v2p.clipSpacePosition = clipSpacePosition;
		v2p.color = input.color * ModelColor;
		v2p.uv = input.uv;
		return v2p;
	}

	p_out PixelMain(v2p_t input)
	{
		p_out output;
		float4 textureColor = diffuseTexture.Sample(diffuseSampler, input.uv);
		float4 vertexColor = input.color;
		float4 color = textureColor * vertexColor;
		clip(color.a - 0.01f);
		output.color = color;
		output.normal = float4(0.f, 0.f, 0.f, 1.f);
		return output;
	}
)";

const char* defaultPostProcessShaderSource = R"(
	Texture2D screenColor : register(t0);
	SamplerState screenSampler : register(s0);
	struct vs_input_t
	{
		float3 modelSpacePosition : POSITION;
		float4 color : COLOR;
		float2 uv : TEXCOORD;
	};
	struct v2p_t{
		float4 clipSpacePosition : SV_POSITION;
		float4 color : COLOR;
		float2 uv : TEXCOORD;
	};
	v2p_t VertexMain(vs_input_t input){
		v2p_t v2p;
		v2p.clipSpacePosition = float4(input.modelSpacePosition, 1.f);
		v2p.color = input.color;
		v2p.uv = input.uv;
		return v2p;
	}
	float4 PixelMain(v2p_t input) : SV_Target0
	{
		float4 textureColor = screenColor.Sample(screenSampler, input.uv);
		float4 vertexColor = input.color;
		float4 color = textureColor * vertexColor;
		return float4(color);
	}
)";

const char* depthResolveShaderSource = R"(
	Texture2DMS<float4> msaaDepthTexture : register(t2);
	SamplerState depthSampler : register(s0);
	struct vs_input_t
	{
		float3 modelSpacePosition : POSITION;
		float4 color : COLOR;
		float2 uv : TEXCOORD;
	};
	struct v2p_t{
		float4 clipSpacePosition : SV_POSITION;
		float4 color : COLOR;
		float2 uv : TEXCOORD;
	};
	v2p_t VertexMain(vs_input_t input){
		v2p_t v2p;
		v2p.clipSpacePosition = float4(input.modelSpacePosition, 1.f);
		v2p.color = input.color;
		v2p.uv = input.uv;
		return v2p;
	}
	float4 PixelMain(v2p_t input) : SV_Target0
	{
		uint2 coords = uint2(input.clipSpacePosition.xy);
		float depth = msaaDepthTexture.Load(coords, 0).r;
		return float4(depth, 0, 0, 1);
	}
)";
Texture2D g_source_tex : register(t0);
SamplerState g_linear_sampler : register(s0);

struct VSOutput {
  float4 position : SV_POSITION;
  float2 texcoord : TEXCOORD0;
};

VSOutput VSMain(uint vertex_id : SV_VertexID) {
  VSOutput output;
  float2 uv = float2((vertex_id << 1) & 2, vertex_id & 2);
  output.texcoord = uv;
  output.position = float4(uv * float2(2.0f, -2.0f) + float2(-1.0f, 1.0f), 0.0f, 1.0f);
  return output;
}

float4 PSMain(VSOutput input) : SV_TARGET {
  return g_source_tex.Sample(g_linear_sampler, input.texcoord);
}

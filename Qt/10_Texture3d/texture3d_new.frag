//#version 110
#version 120

#extension GL_EXT_gpu_shader4 : require
//#extension GL_EXT_gpu_shader4 : enable

#extension GL_ARB_shader_texture_lod : require

varying vec2 VSN_TEXCOORD;

uniform sampler2D VSN_SCENE_COLOR_TEXTURE;
uniform sampler2D VSN_SCENE_DEPTH_TEXTURE;
uniform mat4 VSN_INV_VIEW_PROJECTION;

uniform sampler3D ValueTexture;
uniform sampler1D CoverTexture;

uniform mat4 WorldToTexture;

vec3 ToWorld(vec2 texCoord, float depth)
{
    vec3 screenPos = vec3(texCoord.xy, depth);
    vec4 clipSpace = vec4(screenPos * 2.0 - vec3(1.0), 1.0);
    vec4 position = VSN_INV_VIEW_PROJECTION * clipSpace;

    return position.xyz / position.w;
}

// Texture3D_OneDimension_HalfApperture
const int iWidthSamp3D = 1;

bool bUseRayIntegration = true;

const float alpha = 0.01;
const float betta = 1.0 - alpha;

vec4 ComputeSingle(vec2 vTexCoord)
{
    float depth = texture2D(VSN_SCENE_DEPTH_TEXTURE, vTexCoord).x;
    vec4 accum = vec4(0.0);

    const int steps = 100;
    float depth_step = 1.0 / float(steps);

    float total_transparency = 1.0;

    int iNumSamples = 0;

    for (float d = depth; d >= 0.0 && accum.a < 1.0; d -= depth_step)
    //for (float d = 0.0; d <= depth && accum.a < 1.0; d += depth_step)
    {
        vec3 worldPos = ToWorld(VSN_TEXCOORD, d);
        vec3 valueCoord = (WorldToTexture * vec4(worldPos, 1.0)).xyz;
        vec4 tex3Dvalue;

        if(!bUseRayIntegration)
        {
            // prev
            //tex3Dvalue = texture3DLod(ValueTexture, valueCoord, 0.0);
            // new
            tex3Dvalue = texture3DLod(ValueTexture, valueCoord, 2.0) * 1.2;
        }
        else
        {
            tex3Dvalue = texture3DLod(ValueTexture, valueCoord, 0.0);

            vec4 tex3Dvalue_add = texture3DLod(ValueTexture, valueCoord, float(iWidthSamp3D));

            // Major and Minor Smoothed Coeffs
            //float alpha = 0.01;
            //float betta = 1.0 - alpha;

            tex3Dvalue = tex3Dvalue * alpha + tex3Dvalue_add * betta;
        }

        if (tex3Dvalue.a > 0.0)
        {
            vec4 sample = texture1D(CoverTexture, tex3Dvalue.a);

            float opaque = sample.a;
            //float opaque = 0.9;
            float transparency = 1.0 - opaque;

            total_transparency *= transparency;

            if(!bUseRayIntegration)
            {
                // Find Max Alpha
                if (sample.a > accum.a)
                    accum = sample;
            }
            else
            {
                // Integrating Colors
                //accum.rgb *= transparency;
                accum.rgb += sample.rgb * opaque;
                //accum.rgb += sample.rgb;

                ++iNumSamples;
            }
        }
    }

    if(bUseRayIntegration)
    {
        if(iNumSamples > 0)
            accum.rgb /= (float(iNumSamples) / 5.0);

        // Integrating Alphas
//        accum.rgb /= 5.0;
        float total_opaque = 1.0 - total_transparency;
        accum.a = total_opaque;
    }

    vec4 colorTex = texture2D(VSN_SCENE_COLOR_TEXTURE, vTexCoord);
    // ??? Color and Alpha Saturations
    return vec4(mix(colorTex.rgb, accum.rgb, accum.a  / (colorTex.a + accum.a)), max(colorTex.a, accum.a));
    //return colorTex;
}

void main(void)
{
    vec4 vExact = ComputeSingle(VSN_TEXCOORD);
    gl_FragColor = vExact;
}
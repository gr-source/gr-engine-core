#include "gr-base/render/pipeline/forwardPipeline.hpp"

// #include "gr-base/managers/assetsManager.hpp"

#include "gr-base/render/pipeline/debugPass.hpp"
#include "gr-base/render/pipeline/depthPass.hpp"
#include "gr-base/render/pipeline/scenePass.hpp"
#include "gr-base/render/pipeline/toneMappingPass.hpp"

#include <gr-render/texture.hpp>

TextureRef ForwardPipeline::GetTextureOutput() const
{
    return m_ldr;
}

void ForwardPipeline::Initialize()
{
    m_hdr =
        m_graph.createTexture("SceneColor", {
            .width = 512,
            .height = 512,

            .filter =
                TEXTURE_FILTER_LINEAR,
            .format =
                TEXTURE_FORMAT_RGBA16F,
            .wrap =
                TEXTURE_WRAP_REPEAT,
            .type =
                TEXTURE_TYPE_2D,
            });

    m_depth =
        m_graph.createTexture("SceneDepth", {
            .width = 512,
            .height = 512,

            .filter =
                TEXTURE_FILTER_LINEAR,
            .format =
                TEXTURE_FORMAT_DEPTH,
            .wrap =
                TEXTURE_WRAP_REPEAT,
            .type =
                TEXTURE_TYPE_2D,
            });


    m_ldr =
        m_graph.createTexture("ToneMapped", {
            .width = 512,
            .height = 512,

            .filter =
                TEXTURE_FILTER_LINEAR,
            .format =
                TEXTURE_FORMAT_RGBA8,
            .wrap =
                TEXTURE_WRAP_REPEAT,
            .type =
                TEXTURE_TYPE_2D,
            });


    m_graph.add<ScenePass>("ScenePass", m_hdr, m_depth);
    m_graph.add<DebugPass>("DebugPass", m_hdr, m_depth);
    // m_graph.add<DepthPass>("DepthPass", m_depth, m_ldr);
    m_graph.add<ToneMappingPass>("ToneMappingPass", m_hdr, m_ldr);

    m_graph.compile();
}

#include <gr-render/gRender.h>

void ForwardPipeline::Render(RenderContext& ctx)
{
    // auto& camViewport = camera.viewport;
    if (viewResourceX != ctx.camera->viewport.w  || viewResourceY != ctx.camera->viewport.h)
    {
        resize(ctx.camera->viewport.w, ctx.camera->viewport.h);

        viewResourceX = ctx.camera->viewport.w;
        viewResourceY = ctx.camera->viewport.h;
    }

    gr::gRender::SetViewport(ctx.camera->viewport);

    m_graph.execute(ctx);
}

void ForwardPipeline::resize(uint32_t width, uint32_t height)
{
    // hdr
    m_hdr->width = width;
    m_hdr->height = height;

    m_hdr->bind();
    m_hdr->applyTextureBuffer(nullptr);
    m_hdr->unbind();

    // ldr
    m_ldr->width = width;
    m_ldr->height = height;

    m_ldr->bind();
    m_ldr->applyTextureBuffer(nullptr);
    m_ldr->unbind();

    // depth
    m_depth->width = width;
    m_depth->height = height;

    m_depth->bind();
    m_depth->applyTextureBuffer(nullptr);
    m_depth->unbind();
}



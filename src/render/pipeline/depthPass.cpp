#include "gr-base/render/pipeline/depthPass.hpp"

#include "gr-base/core/renderer.hpp"
#include "gr-base/managers/assetsManager.hpp"

#include <GL/gl.h>
#include <gr-render/texture.hpp>
#include <gr-render/shader.hpp>

#include <iostream>

DepthPass::DepthPass(TextureRef depth, TextureRef ldr) :
    m_depth(depth),
    m_ldr(ldr)
{}

void DepthPass::Setup(RenderGraphBuild& build)
{
    build.Write(m_ldr);
    build.Read(m_depth);

    build.AddColorAttachment(m_ldr);

    clearColor = false;
    clearDepth = true;

    try
    {

    shader = AssetsManager::LoadShader("project://shader/depth")->Get(ShaderVariantFlags_None);
    } catch (const std::exception& e)
    {
        std::cout << e.what() << std::endl;
    }
}

void DepthPass::Execute(RenderContext& ctx)
{
    glDisable(GL_DEPTH_TEST);

    shader->bind();

    glActiveTexture(GL_TEXTURE0);
    m_depth->bind();
    shader->set_uniform("uDepthTexture", 0);
    shader->set_uniform("uNear", ctx.camera->nearPlane);
    shader->set_uniform("uFar", ctx.camera->farPlane);

    Renderer::DrawFullScreenQuad();

    shader->unbind();


    glActiveTexture(GL_TEXTURE0);
    m_depth->unbind();


    glEnable(GL_DEPTH_TEST);
}


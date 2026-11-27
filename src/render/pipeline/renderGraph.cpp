#include "gr-base/render/pipeline/renderGraph.hpp"

#include "gr-base/managers/assetsManager.hpp"
#include "gr-base/render/pipeline/renderPass.hpp"

#include <gr-render/gRender.h>
#include <gr-render/texture.hpp>
#include <gr-render/color.hpp>
#include <gr-render/gl.h>

RenderGraph::~RenderGraph()
{
    for (auto &&[name, texture] : m_textureMap)
        AssetsManager::DestroyTexture(texture);
}

TextureRef RenderGraph::createTexture(const std::string& name, const TextureDesc& desc)
{
    auto it = m_textureMap.find(name);
    if (it != m_textureMap.end())
        return it->second;

    TextureRef texture =
        AssetsManager::CreateTexture(desc);

    m_textureMap.emplace(name, texture);

    return texture;
}

TextureRef RenderGraph::getTexture(const std::string& name) const
{
    auto it = m_textureMap.find(name);
    if (it != m_textureMap.end())
        return it->second;

    return { INVALID_ID32 };
}

void RenderGraph::execute()
{
    uint32_t lastFrameBuffer = -1;
    for (auto& passID : m_passIDs)
    {
        PassInfo& info =
            m_passesInfo[passID];

        if (lastFrameBuffer != info.fbo)
        {
            glBindFramebuffer(GL_FRAMEBUFFER, info.fbo);

            gr::gRender::SetRenderState(gr::GR_CULL, gr::GR_BACK);
            gr::gRender::SetEnable(GR_CULL_FACE, true);

            gr::gRender::SetBackgroundColor(Color::Black());

            if (info.pass->clearColor || info.pass->clearDepth)
            {
                uint32_t mask = 0;
                if (info.pass->clearColor)
                    mask |= gr::GR_COLOR_BUFFER;
                if (info.pass->clearDepth)
                    mask |= gr::GR_DEPTH_BUFFER;

                gr::gRender::SetRenderState(gr::GR_BACKGROUND, mask);
            }
            // glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);

            lastFrameBuffer = info.fbo;
        }

        info.pass->Execute();
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}


#include <unordered_set>
#include <functional>
#include <algorithm>
#include <iostream>

void RenderGraph::compile()
{
    std::unordered_map<TextureID, std::vector<PassID>> readers;

    std::unordered_map<TextureID, std::vector<PassID>> writers;

    for (auto& passID : m_passIDs)
    {
        PassInfo& info =
            m_passesInfo[passID];

        RenderGraphBuild builder;
        info.pass->Setup(builder);

        uint64_t hash = builder.hash();
        if (m_cacheRenderTarget.find(hash) == m_cacheRenderTarget.end())
        {
            FrameBufferDesc desc;
            desc.color = builder.colorAttachments;
            desc.depth = builder.depthAttachment;

            m_cacheRenderTarget.emplace(hash, CreateFrameBuffer(desc));
        }

        info.fbo = m_cacheRenderTarget[hash];

        for (auto& read : builder.reads)
        {
            readers[read].push_back(passID);
        }

        for (auto& write : builder.writes)
        {
            writers[write].push_back(passID);
        }
    }

    std::unordered_map<PassID, std::vector<PassID>> graph;

    for (const auto& [component, componentReaders] : readers)
    {
        auto itWriters = writers.find(component);

        if (itWriters == writers.end())
            continue;

        const auto& componentWriters = itWriters->second;

        for (auto& reader : componentReaders)
        {
            for (auto& writer : componentWriters)
            {
                if (writer == reader)
                    continue;

                graph[reader].push_back(writer);
            }
        }
    }


    for (auto& [systemID, dependencies] : graph)
    {
        std::sort(
            dependencies.begin(),
            dependencies.end()
        );

        dependencies.erase(
            std::unique(
                dependencies.begin(),
                dependencies.end()
            ),
            dependencies.end()
        );
    }

    std::unordered_set<PassID> visited;
    std::unordered_set<PassID> temp;

    std::vector<PassID> order;

    order.reserve(m_passesInfo.size());

    bool hasCycle = false;

    std::function<void(PassID)> dfs =
        [&](PassID node)
    {
        if (hasCycle)
            return;

        if (temp.count(node))
        {
            hasCycle = true;
            return;
        }

        if (visited.count(node))
            return;

        temp.insert(node);

        auto it = graph.find(node);

        if (it != graph.end())
        {
            for (auto& dependency : it->second)
            {
                dfs(dependency);

                if (hasCycle)
                    return;
            }
        }

        temp.erase(node);

        visited.insert(node);

        order.push_back(node);
    };


    for (auto& passID : m_passIDs)
    {
        if (!visited.count(passID))
            dfs(passID);

        if (hasCycle)
            break;
    }

    if (hasCycle)
    {
        throw std::runtime_error(
            "Erro: ciclo detectado na DAG de sistemas!"
        );
    }

    // Temporario
    m_passIDs = order;

    for (auto& id : order)
    {
        const PassInfo& info =
            m_passesInfo[id];

        std::cout << "Pass: " << info.name << ", " << info.fbo << std::endl;
    }

    // m_passes = order;
}

#include <iostream>

uint32_t RenderGraph::CreateFrameBuffer(const FrameBufferDesc& desc)
{
    std::cout << "WW\n";
    uint32_t framebuffer = 0;

    glGenFramebuffers(1, &framebuffer);
    glBindFramebuffer(GL_FRAMEBUFFER, framebuffer);

    std::vector<GLenum> drawBuffers(desc.color.size(), 0);

    for (size_t i = 0; i < desc.color.size(); ++i)
    {
        const GLenum attachment = GL_COLOR_ATTACHMENT0 + i;

        glFramebufferTexture2D(
            GL_FRAMEBUFFER,
            attachment,
            GL_TEXTURE_2D,
            desc.color[i]->id,
            0
        );

        drawBuffers[i] = attachment;
    }

    if (desc.depth)
    {
        glFramebufferTexture2D(
            GL_FRAMEBUFFER,
            GL_DEPTH_ATTACHMENT,
            GL_TEXTURE_2D,
            desc.depth->id,
            0
        );
    }

    if (!drawBuffers.empty())
        glDrawBuffers(static_cast<GLsizei>(drawBuffers.size()), drawBuffers.data());
    else
        glDrawBuffer(GL_NONE);

    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
    {
        throw std::runtime_error("ssss");
        // tratar erro
    }

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    return framebuffer;
}



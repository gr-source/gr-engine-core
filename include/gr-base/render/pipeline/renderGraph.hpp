#pragma once

#include "gr-base/render/renderContext.hpp"
// #include "gr-base/core/default.hpp"
#include "gr-base/core/texture.hpp"

// #include <gr-render/default.hpp>

#include <unordered_map>
#include <string>
#include <memory>
#include <vector>

typedef uint32_t PassID;

class IRenderPass;

class RenderGraph
{
public:
    ~RenderGraph();

    TextureRef createTexture(const std::string& name, const TextureDesc& desc);

    TextureRef getTexture(const std::string& name) const;

    void execute(RenderContext& ctx);

    void compile();

    template <typename T, typename... Args>
    void add(const std::string& name, Args&&... args);

private:
    struct FrameBufferDesc
    {
        std::vector<TextureRef> color;

        TextureRef depth;
    };

    struct PassInfo
    {
        std::shared_ptr<IRenderPass> pass;

        std::string name;

        uint32_t fbo = 0;
    };

    std::unordered_map<uint64_t, uint32_t> m_cacheRenderTarget;

    std::unordered_map<std::string, TextureRef> m_textureMap;

    std::vector<PassInfo> m_passesInfo;

    std::vector<PassID> m_passIDs;

    uint32_t GetOrCreateFrameBuffer(uint64_t hash);

    uint32_t CreateFrameBuffer(const FrameBufferDesc& desc);
};

template <typename T, typename... Args>
inline void RenderGraph::add(const std::string& name, Args&&... args)
{
    m_passesInfo.push_back({ std::make_shared<T>(std::forward<Args>(args)...), name, 0});

    m_passIDs.push_back(m_passesInfo.size() - 1);
}



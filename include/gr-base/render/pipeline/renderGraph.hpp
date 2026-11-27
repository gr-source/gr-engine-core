#pragma once

#include "gr-base/core/default.hpp"
#include "gr-base/core/texture.hpp"

#include <gr-render/default.hpp>

#include <unordered_map>
#include <memory>
#include <vector>

class IRenderPass;

class RenderGraph
{
public:
    ~RenderGraph();

    TextureRef createTexture(const TextureDesc& desc);

    void execute();

    void compile();

    template <typename T, typename... Args>
    void add(Args&&... args);

private:
    struct FrameBufferDesc
    {
        std::vector<TextureRef> color;

        TextureRef depth;
    };

    std::unordered_map<uint64_t, uint32_t> m_cacheRenderTarget;

    std::vector<std::shared_ptr<IRenderPass>> passes;

    std::vector<TextureRef> m_textures;

    uint32_t GetOrCreateFrameBuffer(uint64_t hash);

    uint32_t CreateFrameBuffer(const FrameBufferDesc& desc);

    void Set(std::shared_ptr<IRenderPass> pass);
};

template <typename T, typename... Args>
inline void RenderGraph::add(Args&&... args)
{
    Set(std::make_shared<T>(std::forward<Args>(args)...));
}



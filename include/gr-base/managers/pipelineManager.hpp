#pragma once

#include "gr-base/render/pipeline/default.hpp"
// #include "gr-base/render/default.hpp"

#include "gr-base/render/pipeline/pipelineID.hpp"

#include <memory>
#include <vector>

class PipelineManager
{
public:
    static void Initialize();

    static void Shutdown();

    template <typename T, typename... Args>
    static void Register(PipelineID id, Args&&... args);

    template <typename T>
    static T* Get(PipelineID id);

private:
    static PipelineManager* gPipelineManager;

    std::vector<std::shared_ptr<IPipeline>> pipelines;

    void set(PipelineID id, std::shared_ptr<IPipeline> pipeline);
};

template <typename T, typename... Args>
void PipelineManager::Register(PipelineID id, Args&&... args)
{
    gPipelineManager->set(id, std::make_shared<T>(std::forward<Args>(args)...));
}

template <typename T>
inline T* PipelineManager::Get(PipelineID id)
{
    if (id.value >= gPipelineManager->pipelines.size())
        return nullptr;

    auto pipeline = gPipelineManager->pipelines[id];

    return static_cast<T*>(pipeline != nullptr ? pipeline.get() : nullptr);
}


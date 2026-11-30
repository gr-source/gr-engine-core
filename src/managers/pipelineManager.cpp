#include "gr-base/managers/pipelineManager.hpp"

#include "gr-base/core/console.hpp"
#include "gr-base/render/pipeline/ipipeline.hpp"

PipelineManager* PipelineManager::gPipelineManager = nullptr;

void PipelineManager::Initialize()
{
    if (gPipelineManager == nullptr)
        gPipelineManager = new PipelineManager();
}

void PipelineManager::Shutdown()
{
    if (gPipelineManager != nullptr)
        delete gPipelineManager;
    gPipelineManager = nullptr;
}

// private
void PipelineManager::set(PipelineID id, std::shared_ptr<IPipeline> pipeline)
{
    if (id >= pipelines.size())
        pipelines.resize(id + 1, nullptr);

    try
    {
        pipeline->Initialize();
    } catch (const std::exception& e)
    {
        Console::LogError("[ PipelineManager ] %s", e.what());
        return;
    }

    pipelines[id.value] = pipeline;
}



#ifndef PROTOBUF_GRPC_CLIENT
#define PROTOBUF_GRPC_CLIENT

#include <memory>
#include <string>
#include <vector>

#include "proto_structs.h"

// Forward declaration to avoid heavy includes in the header
namespace grpc
{
    class Channel;
}

namespace agent
{
    class AgentService;
}

class AgentClient
{
public:
    // Construct with an already-created gRPC channel
    AgentClient(std::shared_ptr<grpc::Channel> channel);

public:
    void GDMLAgentsInit(const GDMLAgentInitProps &props);

    ActionBufferRaw Step(const std::vector<AgentStepProp> &props);

    void EndAgentEpisode(int agent_id);

private:
    // (agent::AgentService)* stub_;
};

#endif
#include <grpcpp/grpcpp.h>
#include "agent.grpc.pb.h"
#include "grpc_client.h"

using agent::AgentService;
using agent::InitProps;
using agent::Empty;

static std::unique_ptr<AgentService::Stub> stub_;

AgentClient::AgentClient(std::shared_ptr<grpc::Channel> channel)
{
    stub_ = AgentService::NewStub(channel);
}

void AgentClient::GDMLAgentsInit(const GDMLAgentInitProps &props)
{
    // InitProps request;
    // request.set_num_agents(props.num_agents);
    // request.set_inputs(props.inputs);
    // for (auto i : props.hiddens)
    // {
    //     request.add_hiddens(i);
    // }
    // request.mutable_outputs()->set_continuous_actions(props.num_cont_actions);
    // auto mut_out = request.mutable_outputs();
    // for (auto i : props.disc_actions)
    // {
    //     mut_out->add_discrete_actions(i);
    // }

    // Empty reply;

}

ActionBufferRaw AgentClient::Step(const std::vector<AgentStepProp> &props)
{
    return ActionBufferRaw{};
}

void AgentClient::EndAgentEpisode(int agent_id)
{
}
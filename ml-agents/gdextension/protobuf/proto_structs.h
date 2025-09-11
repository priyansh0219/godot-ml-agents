#ifndef PROTOBUF_PROTO_STRUCTS
#define PROTOBUF_PROTO_STRUCTS

#include <vector>

struct GDMLAgentInitProps
{
    int num_agents;
    int inputs;
    std::vector<int> hiddens;
    int num_cont_actions;
    std::vector<int> disc_actions;
};

struct Vec3f
{
    float x;
    float y;
    float z;
};

struct ActionBufferRaw
{
    std::vector<float> continuous_outputs;
    std::vector<int> discrete_outputs;
};

struct AgentStepProp
{
    int agent_id;
    std::vector<Vec3f> vector_sensor;
    float reward;
    bool done;
};

#endif
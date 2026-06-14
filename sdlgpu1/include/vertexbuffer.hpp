#pragma once
#include "gamestate.hpp"
#include <span>
#include <glm/glm.hpp>

// the vertex input layout
using Vertex = glm::vec3;
//struct Vertex
//{
//    glm::vec3 position;
//};

bool create_vertexbuffer(GameState* const game_state, std::span<Vertex> vertices);
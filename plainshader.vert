#version 410 core

layout(location = 0) in vec4 positionIn;    // 1st attribute buffer = vertex positions

void main() {
   gl_Position = positionIn;       //calculate the position of the model
}

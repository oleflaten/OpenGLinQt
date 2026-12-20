#version 410 core

out vec4 fragmentColor;     //color sent to fragment on screen

void main() {
   fragmentColor = vec4(1, 0.5, 0, 1);   //color given to current fragment (pixel)
}

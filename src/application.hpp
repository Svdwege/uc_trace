#ifndef APPLICATION_HPP_
#define APPLICATION_HPP_

#include "imgui.h"
#include "imgui_internal.h"
#include <SDL3/SDL.h>
#include <SDL3/SDL_opengl.h>

class application {
public:
  application();
  ~application();
  int init();
  bool update();

private:
  SDL_Window *window;
  SDL_GLContext gl_context;
  SDL_WindowFlags window_flags;

  ImVec4 clear_color;
  ImGuiContext *imContext = nullptr;
  ImGuiIO initval = ImGuiIO();
  float main_scale;

  ImVec2 dragStart;
  ImVec2 draggedArea;
};

#endif // APPLICATION_HPP_

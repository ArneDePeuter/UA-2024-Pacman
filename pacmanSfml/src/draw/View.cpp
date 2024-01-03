#include "View.h"

View::View(std::shared_ptr<Camera> camera) : camera(std::move(camera)) {}

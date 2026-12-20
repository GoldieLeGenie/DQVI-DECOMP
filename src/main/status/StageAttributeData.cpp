#pragma thumb on
#include "main/status/StageAttribute.hpp"
#pragma always_inline off

int status::StageAttribute::toramana_;
__declspec(align(4)) status::StageAttribute status::g_StageAttribute;

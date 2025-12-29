#pragma once

#ifdef TASKBLURHOST_EXPORTS
#define TASKBLUR_API __declspec(dllexport)
#else
#define TASKBLUR_API __declspec(dllimport)
#endif

extern "C" {
    TASKBLUR_API void SetTBAlpha(int alpha);
    TASKBLUR_API void RestoreTB();
}
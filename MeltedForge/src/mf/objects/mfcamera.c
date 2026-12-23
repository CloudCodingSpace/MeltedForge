#ifdef __cplusplus
extern "C" {
#endif

#include "mfcamera.h"

void default_update(MFCamera* camera, f64 deltaTime, void* userData) {
    MF_PANIC_IF(!camera->init, mfGetLogger(), "The camera handle provided isn't initialised!");
    bool moved = false;
    
    MFVec3 pos = camera->pos;
    // Key input
    {
        if(mfInputIsKeyPressed(camera->window, MF_KEY_W)) {
            pos = mfVec3Add(pos, mfVec3MulScalar(camera->front, camera->speed * (f32)deltaTime));
            moved = true;
        }
        if(mfInputIsKeyPressed(camera->window, MF_KEY_S)) {
            pos = mfVec3Sub(pos, mfVec3MulScalar(camera->front, camera->speed * (f32)deltaTime));
            moved = true;
        }
        if(mfInputIsKeyPressed(camera->window, MF_KEY_A)) {
            pos = mfVec3Sub(pos, mfVec3MulScalar(camera->right, camera->speed * (f32)deltaTime));
            moved = true;
        }
        if(mfInputIsKeyPressed(camera->window, MF_KEY_D)) {
            pos = mfVec3Add(pos, mfVec3MulScalar(camera->right, camera->speed * (f32)deltaTime));
            moved = true;
        }
        if(mfInputIsKeyPressed(camera->window, MF_KEY_SPACE)) {
            pos = mfVec3Add(pos, mfVec3MulScalar(camera->up, camera->speed * (f32)deltaTime));
            moved = true;
        }
        if(mfInputIsKeyPressed(camera->window, MF_KEY_LEFT_SHIFT)) {
            pos = mfVec3Sub(pos, mfVec3MulScalar(camera->up, camera->speed * (f32)deltaTime));
            moved = true;
        }
    }

    // Mouse update
    {
        if(mfInputIsMBPressed(camera->window, MF_MOUSE_BUTTON_RIGHT)) {
            f64 xpos, ypos;
            mfInputGetMousePos(camera->window, &xpos, &ypos);
            
            if(camera->firstMouse) {
                mfInputDisableMouse(camera->window);
                camera->lastX = (f32)xpos;
                camera->lastY = (f32)ypos;
                camera->firstMouse = false;
            }
            
            f32 xDelta = (xpos - camera->lastX);
            f32 yDelta = (camera->lastY - ypos);
            
            camera->lastX = (f32)xpos;
            camera->lastY = (f32)ypos;
            
            if(xDelta != 0 || yDelta != 0) {
                xDelta *= camera->sensitivity;
                yDelta *= camera->sensitivity;
                
                camera->yaw += xDelta;
                camera->pitch += yDelta;
                
                if(camera->pitch > 89.9f)
                    camera->pitch = 89.9f;
                if(camera->pitch < -89.9f)
                    camera->pitch = -89.9f;
                
                MFVec3 front;
                front.x = (f32)cos(camera->yaw * MF_DEG2RAD_MULTIPLIER) * cos(camera->pitch * MF_DEG2RAD_MULTIPLIER);
                front.y = (f32)sin(camera->pitch * MF_DEG2RAD_MULTIPLIER);
                front.z = (f32)sin(camera->yaw * MF_DEG2RAD_MULTIPLIER) * cos(camera->pitch * MF_DEG2RAD_MULTIPLIER);
                
                camera->front = mfVec3Normalize(front);
                
                moved = true;
            }
        }
        else if(mfInputIsMBReleased(camera->window, MF_MOUSE_BUTTON_RIGHT)) {
            mfInputNormalMouse(camera->window);
            camera->firstMouse = true;
        }
    }
    
    // Update to the matrices & vectors
    {
        camera->right = mfVec3Normalize(mfVec3Cross(camera->front, (MFVec3){0, 1, 0}));
        camera->up = mfVec3Normalize(mfVec3Cross(camera->right, camera->front));
        
        if(!moved)
            return;
        
        float transition = 10.0f;
        camera->pos = mfVec3Add(camera->pos, mfVec3MulScalar(mfVec3Sub(pos, camera->pos), 1.0f - exp(-transition * deltaTime)));
        
        if(camera->height == 0 && camera->width == 0)
            return;
        
        if(camera->constructMatrices)
            camera->constructMatrices(camera);
    }
}

void default_contruct_matrices(MFCamera* camera) {
    MF_PANIC_IF(camera == mfnull, mfGetLogger(), "The camera handle provided shouldn't be null!");
    MF_PANIC_IF(!camera->init, mfGetLogger(), "The camera handle provided isn't initialised!");
    camera->proj = mfMat4Perspective(camera->fov * MF_DEG2RAD_MULTIPLIER, (f32)camera->width/(f32)camera->height, camera->nearPlane, camera->farPlane);
    camera->view = mfMat4LookAt(camera->pos, mfVec3Add(camera->pos, camera->front), camera->up);
}

void mfCameraCreate(MFCamera* camera, MFWindow* window, f32 width, f32 height, f32 fov, f32 nearPlane, f32 farPlane, f32 speed, f32 sensitivity, MFVec3 pos) {
    MF_PANIC_IF(camera == mfnull, mfGetLogger(), "The camera handle provided shouldn't be null!");
    MF_PANIC_IF(camera->init, mfGetLogger(), "The camera handle provided is already initialised!");
    MF_PANIC_IF(window == mfnull, mfGetLogger(), "The window handle provided shouldn't be null!");
    
    camera->pos = pos;
    camera->window = window;
    camera->fov = fov;
    camera->nearPlane = nearPlane;
    camera->farPlane = farPlane;
    camera->sensitivity = sensitivity;
    camera->speed = speed;
    camera->firstMouse = true;
    camera->width = width;
    camera->height = height;

    camera->front = mfVec3Create(0, 0, -1);
    camera->up = mfVec3Create(0, 1, 0);
    camera->right = mfVec3Normalize(mfVec3Cross(camera->up, camera->front));

    camera->yaw = -90.0f;
    camera->pitch = 0.0f;

    camera->update = &default_update;
    camera->constructMatrices = &default_contruct_matrices;

    const MFWindowConfig* config = mfWindowGetConfig(window);
    camera->lastX = config->width/2.0f;
    camera->lastY = config->height/2.0f;

    camera->init = true;
    default_contruct_matrices(camera);
}

void mfCameraDestroy(MFCamera* camera) {
    MF_PANIC_IF(camera == mfnull, mfGetLogger(), "The camera handle provided shouldn't be null!"); 
    MF_PANIC_IF(!camera->init, mfGetLogger(), "The camera handle provided isn't initialised!");

    MF_SETMEM(camera, 0, sizeof(MFCamera));
}

#ifdef __cplusplus
}
#endif

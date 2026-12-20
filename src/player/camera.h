#ifndef CAMERA_H
#define CAMERA_H

#include <cmath>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>


// speed, gravity etc. after applying crouch or sprint
struct MovementStats {
    float speed;
    float gravity;
    float bobSpeed;
    float bobAmount;
};

// possible moves, so the camera doesn't depend on the GLFW keys
enum Camera_Movement {
    FORWARD,
    BACKWARD,
    LEFT,
    RIGHT,
    JUMP,
    CROUCH,
    SPRINT
};


// first person camera, it keeps the position and where we look (yaw/pitch)
class Camera {
public:
    glm::vec3 position = glm::vec3(0.0f, 1.7f, 0.0f); // Eye position
    glm::vec3 front    = glm::vec3(0.0f, 0.0f, -1.0f);
    glm::vec3 up       = glm::vec3(0.0f, 1.0f, 0.0f);
    glm::vec3 right;

    float yaw         = -90.0f;
    float pitch       = 0.0f;
    float speed       = 4.5f;
    float sensitivity = 0.1f;
    float zoom        = 45.0f;

    // Jump physics
    float jumpHeight = 0.0f; // Height of the body above the ground (0 = grounded)
    float velocityY  = 0.0f;
    float gravity    = 20.0f;
    float jumpSpeed  = 7.0f;

    // Crouching physics
    float baseCrouchY  = 1.0f; // Eye height while fully crouched
    float crouchOffset = 0.0f; // Current (smoothed) eye drop caused by crouching

    // Multipliers applied to the base values (1.0 = unchanged)
    float sprintSpeedMultiplier     = 1.5f;
    float sprintBobSpeedMultiplier  = 1.4f;
    float sprintBobAmountMultiplier = 1.3f;

    float crouchSpeedMultiplier     = 0.5f;
    float crouchGravityMultiplier   = 1.2f;
    float crouchBobSpeedMultiplier  = 0.5f;
    float crouchBobAmountMultiplier = 0.5f;

    // Status
    bool isJumping   = false;
    glm::vec2 moveInput = glm::vec2(0.0f); // x = right, y = forward. Set by processMovement, consumed by update
    bool isCrouching = false; // Crouch state for this frame (persists until the next update)
    bool isSprinting = false; // Sprint state for this frame (persists until the next update)
    bool crouchHeld  = false; // Set by processMovement, consumed by update
    bool sprintHeld  = false; // Set by processMovement, consumed by update

    // Bobbing parameters
    float eyeHeight = 1.7f;
    float bobTimer  = 0.0f;
    float bobSpeed  = 10.0f; // Step frequency
    float bobAmount = 0.05f; // Vertical amplitude

    Camera() {
        updateVectors();
    }

    glm::mat4 getViewMatrix() {
        return glm::lookAt(position, position + front, up);
    }

    // changes the base values if we're crouching or sprinting
    // you can't sprint while crouched
    MovementStats getMovementStats() const {
        MovementStats stats{ speed, gravity, bobSpeed, bobAmount };

        if (isCrouching) {
            stats.speed     *= crouchSpeedMultiplier;
            stats.gravity   *= crouchGravityMultiplier;
            stats.bobSpeed  *= crouchBobSpeedMultiplier;
            stats.bobAmount *= crouchBobAmountMultiplier;
        } else if (isSprinting) {
            stats.speed     *= sprintSpeedMultiplier;
            stats.bobSpeed  *= sprintBobSpeedMultiplier;
            stats.bobAmount *= sprintBobAmountMultiplier;
        }

        return stats;
    }

    // only saves which keys are pressed, the movement happens in update()
    void processMovement(Camera_Movement direction) {
        if (direction == FORWARD)  moveInput.y += 1.0f;
        if (direction == BACKWARD) moveInput.y -= 1.0f;
        if (direction == RIGHT)    moveInput.x += 1.0f;
        if (direction == LEFT)     moveInput.x -= 1.0f;

        if (direction == JUMP && !isJumping) {
            velocityY = jumpSpeed;
            isJumping = true;
        }

        if (direction == CROUCH)
            crouchHeld = true;

        if (direction == SPRINT)
            sprintHeld = true;
    }

    // call it every frame even without keys, we could be in the middle of a jump
    // walking, jumping and head bobbing
    void update(float deltaTime) {
        // save crouch/sprint for the next frame too, this way the order of the keys
        // doesn't matter for the speed
        isCrouching = crouchHeld;
        crouchHeld  = false;
        isSprinting = sprintHeld && !isCrouching;
        sprintHeld  = false;

        const MovementStats stats = getMovementStats();

        // sum the directions and normalize once, or else you go faster
        // diagonally. opposite keys cancel each other
        const bool moving = moveInput != glm::vec2(0.0f);
        if (moving) {
            // ignore the y of front, otherwise you fly when you look up
            glm::vec3 walkFront = glm::normalize(glm::vec3(front.x, 0.0f, front.z));
            // right is already horizontal (computed in updateVectors)
            glm::vec3 moveDir = walkFront * moveInput.y + right * moveInput.x;
            position += glm::normalize(moveDir) * stats.speed * deltaTime;
        }
        moveInput = glm::vec2(0.0f);

        // this is only the jump, crouching is done below
        if (isJumping) {
            velocityY  -= stats.gravity * deltaTime;
            jumpHeight += velocityY * deltaTime;
            if (jumpHeight <= 0.0f) {
                jumpHeight = 0.0f;
                velocityY  = 0.0f;
                isJumping  = false;
            }
        }

        // go down smoothly when crouching
        float targetCrouch = isCrouching ? (eyeHeight - baseCrouchY) : 0.0f;
        crouchOffset = glm::mix(crouchOffset, targetCrouch, glm::min(1.0f, 10.0f * deltaTime));

        float bobOffset = 0.0f;
        if (moving && !isJumping) {
            bobTimer += deltaTime * stats.bobSpeed;
            bobOffset = std::sin(bobTimer) * stats.bobAmount;
        } else {
            bobTimer = 0.0f;
        }

        position.y = eyeHeight - crouchOffset + jumpHeight + bobOffset;
    }

    // mouse moved: turn the head
    void processMouse(float xoffset, float yoffset) {
        yaw   += xoffset * sensitivity;
        pitch += yoffset * sensitivity;

        // don't let it go straight up or down or the view flips
        if (pitch > 89.0f)  pitch = 89.0f;
        if (pitch < -89.0f) pitch = -89.0f;

        updateVectors();
    }

    // scroll wheel = zoom
    void processMouseScroll(float yoffset) {
        zoom -= (float)yoffset;
        if (zoom < 1.0f)  zoom = 1.0f;
        if (zoom > 45.0f) zoom = 45.0f;
    }

private:
    // get front, right and up from yaw and pitch
    void updateVectors() {
        glm::vec3 newFront;
        newFront.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
        newFront.y = sin(glm::radians(pitch));
        newFront.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
        front = glm::normalize(newFront);
        right = glm::normalize(glm::cross(front, glm::vec3(0.0f, 1.0f, 0.0f)));
        up    = glm::normalize(glm::cross(right, front));
    }
};

#endif // CAMERA_H

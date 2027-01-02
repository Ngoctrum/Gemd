#include <algorithm>
#include <atomic>
#include <cmath>
#include <cstddef>
#include <cstdint>
#include <limits>
#include <mutex>
#include <pthread.h>
#include <unistd.h>

#include <jni.h>

#include "Includes/Logger.h"
#include "Includes/obfuscate.h"
#include "Includes/Utils.h"
#include "Menu/Setup.h"
#include "Unity/Quaternion.hpp"
#include "Unity/Vector3.hpp"
#include "duymmo/Call_Me.h"

// Runtime aliases from the supplied dump.cs. No fixed RVA is required because
// methods and fields are resolved from IL2CPP metadata at runtime.
namespace RuntimeNames {
constexpr const char *kProjectImage = "Project_d.dll";
constexpr const char *kKyriosNamespace = "Kyrios";
constexpr const char *kActorNamespace = "Kyrios.Actor";
constexpr const char *kGameLogicNamespace = "Assets.Scripts.GameLogic";
constexpr const char *kGameSystemNamespace = "Assets.Scripts.GameSystem";
constexpr const char *kKyriosFrameworkClass = "KyriosFramework";
constexpr const char *kActorManagerClass = "ActorManager";
constexpr const char *kActorLinkerClass = "ActorLinker";
constexpr const char *kActorConfigClass = "ActorConfig";
constexpr const char *kValueLinkerClass = "ValueLinkerComponent";
constexpr const char *kSkillIndicatorClass = "SkillControlIndicator";
constexpr const char *kSkillButtonManagerClass = "CSkillButtonManager";
constexpr const char *kGetActorManagerMethod = "get_actorManager";
constexpr const char *kGetAllHeroesMethod = "GetAllHeros";
constexpr const char *kGetPositionMethod = "get_position";
constexpr const char *kGetRotationMethod = "get_rotation";
constexpr const char *kGetMoveForwardMethod = "get_logicMoveForward";
constexpr const char *kIsHostCampMethod = "IsHostCamp";
constexpr const char *kIsHostPlayerMethod = "IsHostPlayer";
constexpr const char *kGetVisibleMethod = "get_bVisible";
constexpr const char *kGetHpMethod = "get_actorHp";
constexpr const char *kGetMaxHpMethod = "get_actorHpTotal";
constexpr const char *kGetSkillDirectionMethod = "GetUseSkillDirection";
constexpr const char *kUpdateLogicMethod = "UpdateLogic";
constexpr const char *kValueComponentField = "ValueComponent";
constexpr const char *kActorConfigField = "ObjLinker";
constexpr const char *kIsMovingField = "isMoving";
constexpr const char *kConfigIdField = "ConfigID";
constexpr const char *kCurrentSkillSlotField = "m_currentSkillSlotType";
constexpr const char *kIsChargingField = "m_isCharging";
}  // namespace RuntimeNames

namespace Config {
constexpr useconds_t kTickIntervalUs = 4000;
constexpr int kElsuConfigId = 196;
constexpr int kElsuSkillSlot = 2;
constexpr float kMaximumTargetDistance = 25.0F;
constexpr float kMovementLeadScale = 1.0F;
constexpr int kMaximumHeroCount = 128;
std::atomic_bool aimEnabled{false};
std::atomic_int targetMode{1};
}  // namespace Config

namespace ElsuAim {

class ActorLinker;
class ActorManager;
class ValueLinkerComponent;

// ARM64 layout used by List<PoolObjHandle<ActorLinker>> in the supplied dump.
template <typename T>
struct PoolObjHandle {
    uint32_t sequence;
    uint32_t padding;
    T *object;
};

static_assert(sizeof(void *) == 8, "The supplied dump.cs uses an ARM64 layout");
static_assert(sizeof(PoolObjHandle<void>) == 16, "Unexpected PoolObjHandle layout");

struct RuntimeLayout {
    size_t valueComponent = static_cast<size_t>(-1);
    size_t actorConfig = static_cast<size_t>(-1);
    size_t isMoving = static_cast<size_t>(-1);
    size_t configId = static_cast<size_t>(-1);
    size_t currentSkillSlot = static_cast<size_t>(-1);
    size_t isCharging = static_cast<size_t>(-1);
};

struct TargetSnapshot {
    Vector3 localPosition = Vector3::Zero();
    Vector3 targetPosition = Vector3::Zero();
    Vector3 targetMoveForward = Vector3::Zero();
    int localConfigId = 0;
    int skillSlot = -1;
    bool targetMoving = false;
    bool active = false;
};

using GetActorManagerFn = ActorManager *(*)();
using GetAllHeroesFn = List<PoolObjHandle<ActorLinker>> *(*)(ActorManager *);
using GetPositionFn = Vector3 (*)(ActorLinker *);
using GetRotationFn = Quaternion (*)(ActorLinker *);
using GetMoveForwardFn = Vector3 (*)(ActorLinker *);
using ActorBoolFn = bool (*)(ActorLinker *);
using GetHealthFn = int (*)(ValueLinkerComponent *);
using GetSkillDirectionFn = Vector3 (*)(void *, bool);
using UpdateLogicFn = void (*)(void *, int);

RuntimeLayout g_layout;
GetActorManagerFn g_getActorManager = nullptr;
GetAllHeroesFn g_getAllHeroes = nullptr;
GetPositionFn g_getPosition = nullptr;
GetRotationFn g_getRotation = nullptr;
GetMoveForwardFn g_getMoveForward = nullptr;
ActorBoolFn g_isHostCamp = nullptr;
ActorBoolFn g_isHostPlayer = nullptr;
ActorBoolFn g_getVisible = nullptr;
GetHealthFn g_getHealth = nullptr;
GetHealthFn g_getMaxHealth = nullptr;
GetSkillDirectionFn g_originalGetSkillDirection = nullptr;
UpdateLogicFn g_originalUpdateLogic = nullptr;
std::mutex g_targetMutex;
TargetSnapshot g_target;

bool IsValidOffset(size_t offset) {
    return offset != static_cast<size_t>(-1);
}

template <typename T>
T ReadField(void *instance, size_t offset) {
    return *reinterpret_cast<T *>(reinterpret_cast<uintptr_t>(instance) + offset);
}

bool IsFinite(const Vector3 &value) {
    return std::isfinite(value.X) && std::isfinite(value.Y) && std::isfinite(value.Z);
}

Vector3 RotateForward(const Quaternion &rotation) {
    const Vector3 forward(0.0F, 0.0F, 1.0F);
    const Vector3 axis(rotation.X, rotation.Y, rotation.Z);
    const Vector3 firstCross = Vector3::Cross(axis, forward);
    const Vector3 secondCross = Vector3::Cross(axis, firstCross);
    return forward + firstCross * (2.0F * rotation.W) + secondCross * 2.0F;
}

float SquaredDistance(const Vector3 &left, const Vector3 &right) {
    const float x = left.X - right.X;
    const float y = left.Y - right.Y;
    const float z = left.Z - right.Z;
    return x * x + y * y + z * z;
}

Vector3 SkillDirection(const Vector3 &origin, const Vector3 &target,
                       bool targetMoving, const Vector3 &moveForward) {
    Vector3 predictedTarget = target;
    if (targetMoving && IsFinite(moveForward)) {
        predictedTarget += moveForward * Config::kMovementLeadScale;
    }
    return Vector3::Normalized(predictedTarget - origin);
}

void ClearTarget() {
    std::lock_guard<std::mutex> lock(g_targetMutex);
    g_target = TargetSnapshot{};
}

ActorLinker *GetHandleObject(List<PoolObjHandle<ActorLinker>> *heroes, int index) {
    if (heroes == nullptr || heroes->items == nullptr || index < 0 || index >= heroes->getSize()) {
        return nullptr;
    }
    return heroes->getItems()[index].object;
}

ValueLinkerComponent *GetValueComponent(ActorLinker *actor) {
    if (actor == nullptr) {
        return nullptr;
    }
    return ReadField<ValueLinkerComponent *>(actor, g_layout.valueComponent);
}

int GetActorConfigId(ActorLinker *actor) {
    if (actor == nullptr) {
        return 0;
    }
    void *config = ReadField<void *>(actor, g_layout.actorConfig);
    return config == nullptr ? 0 : ReadField<int>(config, g_layout.configId);
}

bool IsActorMoving(ActorLinker *actor) {
    return actor != nullptr && ReadField<bool>(actor, g_layout.isMoving);
}

void UpdateTarget(int skillSlot, bool isCharging) {
    ActorManager *manager = g_getActorManager == nullptr ? nullptr : g_getActorManager();
    List<PoolObjHandle<ActorLinker>> *heroes =
        manager == nullptr || g_getAllHeroes == nullptr ? nullptr : g_getAllHeroes(manager);
    if (heroes == nullptr || heroes->getSize() <= 0 ||
        heroes->getSize() > Config::kMaximumHeroCount || heroes->items == nullptr) {
        ClearTarget();
        return;
    }

    ActorLinker *localActor = nullptr;
    for (int index = 0; index < heroes->getSize(); ++index) {
        ActorLinker *actor = GetHandleObject(heroes, index);
        if (actor != nullptr && g_isHostPlayer(actor)) {
            localActor = actor;
            break;
        }
    }

    if (localActor == nullptr || GetActorConfigId(localActor) != Config::kElsuConfigId) {
        ClearTarget();
        return;
    }

    const Vector3 localPosition = g_getPosition(localActor);
    const Vector3 localForward = RotateForward(g_getRotation(localActor));
    if (!IsFinite(localPosition) || !IsFinite(localForward)) {
        ClearTarget();
        return;
    }

    const int mode = std::clamp(Config::targetMode.load(std::memory_order_relaxed), 0, 3);
    if (mode == 3 && !isCharging) {
        ClearTarget();
        return;
    }

    ActorLinker *bestActor = nullptr;
    float bestScore = std::numeric_limits<float>::infinity();
    float bestTieBreaker = std::numeric_limits<float>::infinity();

    for (int index = 0; index < heroes->getSize(); ++index) {
        ActorLinker *actor = GetHandleObject(heroes, index);
        if (actor == nullptr || actor == localActor || g_isHostCamp(actor) || !g_getVisible(actor)) {
            continue;
        }

        ValueLinkerComponent *values = GetValueComponent(actor);
        if (values == nullptr) {
            continue;
        }

        const int health = g_getHealth(values);
        const int maximumHealth = g_getMaxHealth(values);
        if (health <= 0 || maximumHealth <= 0) {
            continue;
        }

        const Vector3 position = g_getPosition(actor);
        if (!IsFinite(position)) {
            continue;
        }

        const float distance = Vector3::Distance(localPosition, position);
        if (!std::isfinite(distance) || distance > Config::kMaximumTargetDistance) {
            continue;
        }

        const bool moving = IsActorMoving(actor);
        const Vector3 moveForward = g_getMoveForward(actor);
        const Vector3 direction = SkillDirection(localPosition, position, moving, moveForward);

        float score = 0.0F;
        float tieBreaker = static_cast<float>(health);
        switch (mode) {
            case 0:
                score = static_cast<float>(health) / static_cast<float>(maximumHealth);
                break;
            case 1:
                score = static_cast<float>(health);
                break;
            case 2:
                score = distance;
                break;
            case 3:
                score = SquaredDistance(localForward, direction);
                break;
            default:
                continue;
        }

        const bool betterScore = score < bestScore;
        const bool equalScore = std::fabs(score - bestScore) <= 0.0001F;
        if (betterScore || (equalScore && tieBreaker < bestTieBreaker)) {
            bestActor = actor;
            bestScore = score;
            bestTieBreaker = tieBreaker;
        }
    }

    if (bestActor == nullptr) {
        ClearTarget();
        return;
    }

    TargetSnapshot next;
    next.localPosition = localPosition;
    next.targetPosition = g_getPosition(bestActor);
    next.targetMoveForward = g_getMoveForward(bestActor);
    next.localConfigId = Config::kElsuConfigId;
    next.skillSlot = skillSlot;
    next.targetMoving = IsActorMoving(bestActor);
    next.active = IsFinite(next.targetPosition) && IsFinite(next.targetMoveForward);

    std::lock_guard<std::mutex> lock(g_targetMutex);
    g_target = next;
}

Vector3 HookGetSkillDirection(void *instance, bool isTouchUse) {
    TargetSnapshot snapshot;
    {
        std::lock_guard<std::mutex> lock(g_targetMutex);
        snapshot = g_target;
    }

    if (Config::aimEnabled.load(std::memory_order_relaxed) && snapshot.active &&
        snapshot.localConfigId == Config::kElsuConfigId &&
        snapshot.skillSlot == Config::kElsuSkillSlot) {
        const Vector3 direction = SkillDirection(
            snapshot.localPosition,
            snapshot.targetPosition,
            snapshot.targetMoving,
            snapshot.targetMoveForward);
        if (IsFinite(direction) && direction != Vector3::Zero()) {
            return direction;
        }
    }

    return g_originalGetSkillDirection(instance, isTouchUse);
}

void HookUpdateLogic(void *instance, int delta) {
    if (Config::aimEnabled.load(std::memory_order_relaxed) && instance != nullptr) {
        const int skillSlot = ReadField<int>(instance, g_layout.currentSkillSlot);
        const bool isCharging = ReadField<bool>(instance, g_layout.isCharging);
        UpdateTarget(skillSlot, isCharging);
    } else {
        ClearTarget();
    }

    g_originalUpdateLogic(instance, delta);
}

void *ResolveMethod(const char *namespaze, const char *clazz,
                    const char *method, int argumentCount) {
    return IL2Cpp::Il2CppGetMethodOffset(
        RuntimeNames::kProjectImage, namespaze, clazz, method, argumentCount);
}

size_t ResolveField(const char *namespaze, const char *clazz, const char *field) {
    return IL2Cpp::Il2CppGetFieldOffset(
        RuntimeNames::kProjectImage, namespaze, clazz, field);
}

bool ResolveRuntime() {
    g_getActorManager = reinterpret_cast<GetActorManagerFn>(ResolveMethod(
        RuntimeNames::kKyriosNamespace, RuntimeNames::kKyriosFrameworkClass,
        RuntimeNames::kGetActorManagerMethod, 0));
    g_getAllHeroes = reinterpret_cast<GetAllHeroesFn>(ResolveMethod(
        RuntimeNames::kActorNamespace, RuntimeNames::kActorManagerClass,
        RuntimeNames::kGetAllHeroesMethod, 0));
    g_getPosition = reinterpret_cast<GetPositionFn>(ResolveMethod(
        RuntimeNames::kActorNamespace, RuntimeNames::kActorLinkerClass,
        RuntimeNames::kGetPositionMethod, 0));
    g_getRotation = reinterpret_cast<GetRotationFn>(ResolveMethod(
        RuntimeNames::kActorNamespace, RuntimeNames::kActorLinkerClass,
        RuntimeNames::kGetRotationMethod, 0));
    g_getMoveForward = reinterpret_cast<GetMoveForwardFn>(ResolveMethod(
        RuntimeNames::kActorNamespace, RuntimeNames::kActorLinkerClass,
        RuntimeNames::kGetMoveForwardMethod, 0));
    g_isHostCamp = reinterpret_cast<ActorBoolFn>(ResolveMethod(
        RuntimeNames::kActorNamespace, RuntimeNames::kActorLinkerClass,
        RuntimeNames::kIsHostCampMethod, 0));
    g_isHostPlayer = reinterpret_cast<ActorBoolFn>(ResolveMethod(
        RuntimeNames::kActorNamespace, RuntimeNames::kActorLinkerClass,
        RuntimeNames::kIsHostPlayerMethod, 0));
    g_getVisible = reinterpret_cast<ActorBoolFn>(ResolveMethod(
        RuntimeNames::kActorNamespace, RuntimeNames::kActorLinkerClass,
        RuntimeNames::kGetVisibleMethod, 0));
    g_getHealth = reinterpret_cast<GetHealthFn>(ResolveMethod(
        RuntimeNames::kActorNamespace, RuntimeNames::kValueLinkerClass,
        RuntimeNames::kGetHpMethod, 0));
    g_getMaxHealth = reinterpret_cast<GetHealthFn>(ResolveMethod(
        RuntimeNames::kActorNamespace, RuntimeNames::kValueLinkerClass,
        RuntimeNames::kGetMaxHpMethod, 0));

    g_layout.valueComponent = ResolveField(
        RuntimeNames::kActorNamespace, RuntimeNames::kActorLinkerClass,
        RuntimeNames::kValueComponentField);
    g_layout.actorConfig = ResolveField(
        RuntimeNames::kActorNamespace, RuntimeNames::kActorLinkerClass,
        RuntimeNames::kActorConfigField);
    g_layout.isMoving = ResolveField(
        RuntimeNames::kActorNamespace, RuntimeNames::kActorLinkerClass,
        RuntimeNames::kIsMovingField);
    g_layout.configId = ResolveField(
        RuntimeNames::kGameLogicNamespace, RuntimeNames::kActorConfigClass,
        RuntimeNames::kConfigIdField);
    g_layout.currentSkillSlot = ResolveField(
        RuntimeNames::kGameSystemNamespace, RuntimeNames::kSkillButtonManagerClass,
        RuntimeNames::kCurrentSkillSlotField);
    g_layout.isCharging = ResolveField(
        RuntimeNames::kGameSystemNamespace, RuntimeNames::kSkillButtonManagerClass,
        RuntimeNames::kIsChargingField);

    return g_getActorManager != nullptr && g_getAllHeroes != nullptr &&
           g_getPosition != nullptr && g_getRotation != nullptr &&
           g_getMoveForward != nullptr && g_isHostCamp != nullptr &&
           g_isHostPlayer != nullptr && g_getVisible != nullptr &&
           g_getHealth != nullptr && g_getMaxHealth != nullptr &&
           IsValidOffset(g_layout.valueComponent) &&
           IsValidOffset(g_layout.actorConfig) &&
           IsValidOffset(g_layout.isMoving) &&
           IsValidOffset(g_layout.configId) &&
           IsValidOffset(g_layout.currentSkillSlot) &&
           IsValidOffset(g_layout.isCharging);
}

bool Install() {
    if (!ResolveRuntime()) {
        LOGE("Elsu aim: failed to resolve a method or field from IL2CPP metadata");
        return false;
    }

    void *getDirection = ResolveMethod(
        RuntimeNames::kGameLogicNamespace, RuntimeNames::kSkillIndicatorClass,
        RuntimeNames::kGetSkillDirectionMethod, 1);
    void *updateLogic = ResolveMethod(
        RuntimeNames::kGameSystemNamespace, RuntimeNames::kSkillButtonManagerClass,
        RuntimeNames::kUpdateLogicMethod, 1);
    if (getDirection == nullptr || updateLogic == nullptr) {
        LOGE("Elsu aim: hook target missing in the supplied game version");
        return false;
    }

    Tools::Hook(getDirection, reinterpret_cast<void *>(HookGetSkillDirection),
                reinterpret_cast<void **>(&g_originalGetSkillDirection));
    Tools::Hook(updateLogic, reinterpret_cast<void *>(HookUpdateLogic),
                reinterpret_cast<void **>(&g_originalUpdateLogic));

    const bool installed = g_originalGetSkillDirection != nullptr &&
                           g_originalUpdateLogic != nullptr;
    LOGI("Elsu aim hooks installed: %s", installed ? "yes" : "no");
    return installed;
}

}  // namespace ElsuAim

void *hack_thread(void *) {
    while (!isLibraryLoaded("libil2cpp.so")) {
        usleep(Config::kTickIntervalUs);
    }

    IL2Cpp::Il2CppAttach();
    ElsuAim::Install();
    return nullptr;
}

jobjectArray GetFeatureList(JNIEnv *env, jobject) {
    const char *features[] = {
        OBFUSCATE("Category_Elsu Aim (ARM64)"),
        OBFUSCATE("0_Toggle_Enable Elsu Skill 2 Aim"),
        OBFUSCATE("1_RadioButton_Target_Lowest HP %,Lowest HP,Nearest,Nearest Crosshair"),
        OBFUSCATE("TextView_Runtime methods and fields resolve from dump metadata"),
    };

    const int featureCount = static_cast<int>(sizeof(features) / sizeof(features[0]));
    jobjectArray result = env->NewObjectArray(
        featureCount, env->FindClass(OBFUSCATE("java/lang/String")), env->NewStringUTF(""));
    for (int index = 0; index < featureCount; ++index) {
        env->SetObjectArrayElement(result, index, env->NewStringUTF(features[index]));
    }
    return result;
}

void Changes(JNIEnv *, jclass, jobject, jint featureNumber, jstring,
             jint value, jboolean enabled, jstring) {
    switch (featureNumber) {
        case 0:
            Config::aimEnabled.store(enabled == JNI_TRUE, std::memory_order_relaxed);
            if (enabled != JNI_TRUE) {
                ElsuAim::ClearTarget();
            }
            break;
        case 1:
            Config::targetMode.store(std::clamp(static_cast<int>(value) - 1, 0, 3),
                                     std::memory_order_relaxed);
            break;
        default:
            break;
    }
}

__attribute__((constructor))
void lib_main() {
    pthread_t thread;
    if (pthread_create(&thread, nullptr, hack_thread, nullptr) == 0) {
        pthread_detach(thread);
    }
}

int RegisterMenu(JNIEnv *env) {
    JNINativeMethod methods[] = {
        {OBFUSCATE("Icon"), OBFUSCATE("()Ljava/lang/String;"), reinterpret_cast<void *>(Icon)},
        {OBFUSCATE("IconWebViewData"), OBFUSCATE("()Ljava/lang/String;"), reinterpret_cast<void *>(IconWebViewData)},
        {OBFUSCATE("IsGameLibLoaded"), OBFUSCATE("()Z"), reinterpret_cast<void *>(isGameLibLoaded)},
        {OBFUSCATE("Init"), OBFUSCATE("(Landroid/content/Context;Landroid/widget/TextView;Landroid/widget/TextView;)V"), reinterpret_cast<void *>(Init)},
        {OBFUSCATE("SettingsList"), OBFUSCATE("()[Ljava/lang/String;"), reinterpret_cast<void *>(SettingsList)},
        {OBFUSCATE("GetFeatureList"), OBFUSCATE("()[Ljava/lang/String;"), reinterpret_cast<void *>(GetFeatureList)},
    };

    jclass clazz = env->FindClass(OBFUSCATE("com/android/support/Menu"));
    return clazz != nullptr &&
                   env->RegisterNatives(clazz, methods, sizeof(methods) / sizeof(methods[0])) == 0
               ? JNI_OK
               : JNI_ERR;
}

int RegisterPreferences(JNIEnv *env) {
    JNINativeMethod methods[] = {
        {OBFUSCATE("Changes"), OBFUSCATE("(Landroid/content/Context;ILjava/lang/String;IZLjava/lang/String;)V"), reinterpret_cast<void *>(Changes)},
    };

    jclass clazz = env->FindClass(OBFUSCATE("com/android/support/Preferences"));
    return clazz != nullptr &&
                   env->RegisterNatives(clazz, methods, sizeof(methods) / sizeof(methods[0])) == 0
               ? JNI_OK
               : JNI_ERR;
}

int RegisterMain(JNIEnv *env) {
    JNINativeMethod methods[] = {
        {OBFUSCATE("CheckOverlayPermission"), OBFUSCATE("(Landroid/content/Context;)V"), reinterpret_cast<void *>(CheckOverlayPermission)},
    };

    jclass clazz = env->FindClass(OBFUSCATE("com/android/support/Main"));
    return clazz != nullptr &&
                   env->RegisterNatives(clazz, methods, sizeof(methods) / sizeof(methods[0])) == 0
               ? JNI_OK
               : JNI_ERR;
}

extern "C" JNIEXPORT jint JNICALL JNI_OnLoad(JavaVM *vm, void *) {
    JNIEnv *env = nullptr;
    if (vm->GetEnv(reinterpret_cast<void **>(&env), JNI_VERSION_1_6) != JNI_OK ||
        env == nullptr) {
        return JNI_ERR;
    }
    if (RegisterMenu(env) != JNI_OK || RegisterPreferences(env) != JNI_OK ||
        RegisterMain(env) != JNI_OK) {
        return JNI_ERR;
    }
    return JNI_VERSION_1_6;
}

/*====== AIM ĐÓN ĐẦU ====== */
#include "Unity/unity.h"
#include "Unity/Vector3.hpp"
#include "Unity/VInt3.hpp"
#include <cmath>

#define OBFUSCATE_METHOD(image, namespaze, clazz, name, args) \
IL2Cpp::Il2CppGetMethodOffset(OBFUSCATE(image), OBFUSCATE(namespaze), OBFUSCATE(clazz), OBFUSCATE(name), args)


class Camera {
	public:
        static Camera *get_main() {
        Camera *(*get_main_) () = (Camera *(*)())OBFUSCATE_METHOD("UnityEngine.CoreModule.dll", "UnityEngine", "Camera", "get_main", 0);
        return get_main_();
    }
	
    Vector3 WorldToScreenPoint(Vector3 position) {
        Vector3 (*WorldToScreenPoint_)(Camera *camera, Vector3 position) = (Vector3 (*)(Camera *, Vector3))OBFUSCATE_METHOD("UnityEngine.CoreModule.dll", "UnityEngine", "Camera", "WorldToScreenPoint", 1);
        return WorldToScreenPoint_(this, position);
    }
};

class ValueLinkerComponent {
    public:
        int get_actorHp() {
            int (*get_actorHp_)(ValueLinkerComponent * objLinkerWrapper) = (int (*)(ValueLinkerComponent *))OBFUSCATE_METHOD("Project_d.dll", "Kyrios.Actor", "ValueLinkerComponent", "get_actorHp", 0);
            return get_actorHp_(this);
        }

        int get_actorHpTotal() {
            int (*get_actorHpTotal_)(ValueLinkerComponent * objLinkerWrapper) =
                (int (*)(ValueLinkerComponent *))OBFUSCATE_METHOD("Project_d.dll", "Kyrios.Actor", "ValueLinkerComponent", "get_actorHpTotal", 0);
            return get_actorHpTotal_(this);
        }
};



class CActorInfo {
    public:
        string *ActorName() {
            return *(string **)((uintptr_t)this + 0xC);
        }

        int hudHeight() {
            return *(int *)((uintptr_t)this + 0x70); 
        }
};


class ActorConfig{
	public:
	
	int ConfigID() {
		return *(int *) ((uintptr_t) this + 0x10); //public Int32 ConfigID; // 0x10
	}
};


class ActorLinker {
    public:
        ValueLinkerComponent *ValueComponent() {
            return *(ValueLinkerComponent **)((uintptr_t)this + 0x18); //public ValueLinkerComponent ValueComponent; // 0x18

        }

        ActorConfig *ObjLinker() {
            return *(ActorConfig **) ((uintptr_t) this + 0x9C); //public ActorConfig ObjLinker; // 0x9C
        }

        Vector3 get_position() {
            Vector3 (*get_position_)(ActorLinker * linker) = (Vector3(*)(ActorLinker *))OBFUSCATE_METHOD("Project_d.dll", "Kyrios.Actor", "ActorLinker", "get_position", 0);
            return get_position_(this);
        }
        Quaternion get_rotation() {
            Quaternion (*get_rotation_)(ActorLinker *linker) = (Quaternion (*)(ActorLinker *))OBFUSCATE_METHOD("Project_d.dll", "Kyrios.Actor", "ActorLinker", "get_rotation", 0);
            return get_rotation_(this);
        }
        bool IsHostCamp() {
            bool (*IsHostCamp_)(ActorLinker *linker) = (bool (*)(ActorLinker *))OBFUSCATE_METHOD("Project_d.dll", "Kyrios.Actor", "ActorLinker", "IsHostCamp", 0);
            return IsHostCamp_(this);
        }
        
        bool IsHostPlayer() {
            bool (*IsHostPlayer_)(ActorLinker *linker) = (bool (*)(ActorLinker *))OBFUSCATE_METHOD("Project_d.dll", "Kyrios.Actor", "ActorLinker", "IsHostPlayer", 0);
            return IsHostPlayer_(this);
        }
        bool isMoving() {
            return *(bool *) ((uintptr_t) this + 0x2F2); //	public bool isMoving; // 0x2F2
        }

        Vector3 get_logicMoveForward() {
            Vector3 (*get_logicMoveForward_)(ActorLinker *linker) = (Vector3 (*)(ActorLinker *))OBFUSCATE_METHOD("Project_d.dll", "Kyrios.Actor", "ActorLinker", "get_logicMoveForward", 0);
            return get_logicMoveForward_(this);
        }
        bool get_bVisible() {
            bool (*get_bVisible_)(ActorLinker *linker) = (bool (*)(ActorLinker *))OBFUSCATE_METHOD("Project_d.dll", "Kyrios.Actor", "ActorLinker", "get_bVisible", 0);
            return get_bVisible_(this);
        }
            
};

class ActorManager {
	public:
	
	List<ActorLinker *> *GetAllHeros() {
		List<ActorLinker *> *(*_GetAllHeros)(ActorManager *actorManager) = (List<ActorLinker *> *(*)(ActorManager *))OBFUSCATE_METHOD("Project_d.dll", "Kyrios.Actor", "ActorManager", "GetAllHeros", 0);
		return _GetAllHeros(this);
	}
};

class KyriosFramework {
	public:
	
	static ActorManager *get_actorManager() {
		auto get_actorManager_ = (ActorManager *(*)())OBFUSCATE_METHOD("Project_d.dll", "Kyrios", "KyriosFramework", "get_actorManager", 0);
		return get_actorManager_();
	}
};

class PlayerMovement {
public:
    static Vector3 get_velocity(PlayerMovement* instance) {
        if (instance == nullptr) return Vector3::Zero();

        VInt3 vint3_velocity = ((VInt3(*)(PlayerMovement*))OBFUSCATE_METHOD("Project.Plugins_d.dll", "NucleusDrive.Logic", "PlayerMovement", "get_velocity", 0))(instance);
        return Vector3(vint3_velocity.X / 1000.0f, vint3_velocity.Y / 1000.0f, vint3_velocity.Z / 1000.0f); // Sử dụng X, Y, Z
    }

    static Vector3 VInt3ToVector3(VInt3 vint3) {
        return Vector3(vint3.X / 1000.0f, vint3.Y / 1000.0f, vint3.Z / 1000.0f); // Sử dụng X, Y, Z
    }
};

class LActorRoot {
public:
    // ... (các khai báo khác)

    VInt3* _location() {
        return (VInt3*)((uintptr_t)this + 0x80); //private VInt3 _location; // 0x80
    }

    // Cách gọi thẳng vector3 của get_vec3 thông qua _location
    Vector3 get_location_vec3() {
       // return _location()->get_vec3();
    }
};





struct EntityInfo {
    Vector3 myPos;
	Vector3 enemyPos;
	Vector3 moveForward;
	int ConfigID;
	bool isMoving;
};

EntityInfo EnemyTarget;



Vector3 RotateVectorByQuaternion(Quaternion q) {
	Vector3 v(0.0f, 0.0f, 1.0f);
    float w = q.W, x = q.X, y = q.Y, z = q.Z;

    Vector3 u(x, y, z);
    Vector3 cross1 = Vector3::Cross(u, v);
    Vector3 cross2 = Vector3::Cross(u, cross1);
    Vector3 result = v + 2.0f * cross1 * w + 2.0f * cross2;

    return result;
}

float SquaredDistance(Vector3 v, Vector3 o) {
	return (v.X - o.X) * (v.X - o.X) + (v.Y - o.Y) * (v.Y - o.Y) + (v.Z - o.Z) * (v.Z - o.Z);
}

Vector3 calculateSkillDirection(Vector3 myPosi, Vector3 enemyPosi, bool isMoving, Vector3 moveForward) {
	if (isMoving) {enemyPosi += moveForward;}
    Vector3 direction = enemyPosi - myPosi;
    direction.Normalize();
	return direction;
}

bool AimSkill;
bool isCharging;
int mode = 0, aimType = 1, drawType = 2, skillSlot;


Vector3 (*_GetUseSkillDirection)(void *instance, bool isTouchUse);
Vector3 GetUseSkillDirection(void *instance, bool isTouchUse){
	if (instance != NULL && AimSkill && EnemyTarget.ConfigID == 196) {
		if (EnemyTarget.myPos != Vector3::Zero() && EnemyTarget.enemyPos != Vector3::Zero() && skillSlot == 2) {
			return calculateSkillDirection(EnemyTarget.myPos, EnemyTarget.enemyPos, EnemyTarget.isMoving, EnemyTarget.moveForward);
		}
	}
	return _GetUseSkillDirection(instance, isTouchUse);
}

uintptr_t m_isCharging, m_currentSkillSlotType;
void (*_UpdateLogic)(void *instance, int delta);
void UpdateLogic(void *instance, int delta){
	if (instance != NULL) {
		isCharging = *(bool *)((uintptr_t)instance + 0x56); //private bool m_isCharging; // 0x56
		skillSlot = *(int *)((uintptr_t)instance + 0x2C); //private SkillSlotType m_currentSkillSlotType; // 0x2C
	}
	
	
	if (AimSkill)
	{
		Quaternion rotation;
		float minDistance = std::numeric_limits<float>::infinity();
		float minDirection = std::numeric_limits<float>::infinity();
		float minHealth = std::numeric_limits<float>::infinity();
		float minHealth2 = std::numeric_limits<float>::infinity();
		float minHealthPercent = std::numeric_limits<float>::infinity();
		ActorLinker *Entity = nullptr;
		
		ActorManager *get_actorManager = KyriosFramework::get_actorManager();
		if (get_actorManager == nullptr) return;

		List<ActorLinker *> *GetAllHeros = get_actorManager->GetAllHeros();
		if (GetAllHeros == nullptr) return;

		ActorLinker **actorLinkers = (ActorLinker **) GetAllHeros->getItems();

		for (int i = 0; i < GetAllHeros->getSize(); i++)
		{
			ActorLinker *actorLinker = actorLinkers[(i *2) + 1];
			if (actorLinker == nullptr) continue;
		
			if (actorLinker->IsHostPlayer()) {
				rotation = actorLinker->get_rotation();
				EnemyTarget.myPos = actorLinker->get_position();
				EnemyTarget.ConfigID = actorLinker->ObjLinker()->ConfigID();
			}
		
			if (actorLinker->IsHostCamp() || !actorLinker->get_bVisible() || actorLinker->ValueComponent()->get_actorHp() < 1) continue;
		
			Vector3 EnemyPos = actorLinker->get_position();
			float Health = actorLinker->ValueComponent()->get_actorHp();
			float MaxHealth = actorLinker->ValueComponent()->get_actorHpTotal();
			int HealthPercent = (int)std::round((float)Health / MaxHealth * 100);
			float Distance = Vector3::Distance(EnemyTarget.myPos, EnemyPos);
			float Direction = SquaredDistance(RotateVectorByQuaternion(rotation), calculateSkillDirection(EnemyTarget.myPos, EnemyPos, actorLinker->isMoving(), actorLinker->get_logicMoveForward()));
			
			if (Distance < 25.f)
			{
				if (aimType == 0)
				{
					if (HealthPercent < minHealthPercent)
					{
						Entity = actorLinker;
						minHealthPercent = HealthPercent;
					}
				
					if (HealthPercent == minHealthPercent && Health < minHealth2)
					{
						Entity = actorLinker;
						minHealth2 = Health;
						minHealthPercent = HealthPercent;
					}
				}
			
				if (aimType == 1 && Health < minHealth)
				{
					Entity = actorLinker;
					minHealth = Health;
				}
				
				if (aimType == 2 && Distance < minDistance)
				{
					Entity = actorLinker;
					minDistance = Distance;
				}
			
				if (aimType == 3 && Direction < minDirection && isCharging)
				{
					Entity = actorLinker;
					minDirection = Direction;
				}
			}
		}
		if (Entity == nullptr) {
            EnemyTarget.enemyPos = Vector3::Zero();
            EnemyTarget.moveForward = Vector3::Zero();
            EnemyTarget.ConfigID = 0; // Hoặc một giá trị mặc định khác
            EnemyTarget.isMoving = false;
        }
		if (Entity != NULL)
		{
			float nDistance = Vector3::Distance(EnemyTarget.myPos, Entity->get_position());
			if (nDistance > 25.f || Entity->ValueComponent()->get_actorHp() < 1)
			{
				EnemyTarget.enemyPos = Vector3::Zero();
				EnemyTarget.moveForward = Vector3::Zero();
				minDistance = std::numeric_limits<float>::infinity();
				minDirection = std::numeric_limits<float>::infinity();
				minHealth = std::numeric_limits<float>::infinity();
				minHealth2 = std::numeric_limits<float>::infinity();
				minHealthPercent = std::numeric_limits<float>::infinity();
				Entity = nullptr;
			}
					
			else
			{
				EnemyTarget.enemyPos =  Entity->get_position();
				EnemyTarget.moveForward = Entity->get_logicMoveForward();
				EnemyTarget.isMoving = Entity->isMoving();
			}
		}
		
		if (Entity != NULL && aimType == 3 && !isCharging)
		{
			EnemyTarget.enemyPos = Vector3::Zero();
			EnemyTarget.moveForward = Vector3::Zero();
			minDirection = std::numeric_limits<float>::infinity();
			Entity = nullptr;
		}
		
		if ((Entity != NULL || EnemyTarget.enemyPos != Vector3::Zero()) && get_actorManager == nullptr)
		{
			EnemyTarget.enemyPos = Vector3::Zero();
			EnemyTarget.moveForward = Vector3::Zero();
			minDistance = std::numeric_limits<float>::infinity();
			minDirection = std::numeric_limits<float>::infinity();
			minHealth = std::numeric_limits<float>::infinity();
			minHealth2 = std::numeric_limits<float>::infinity();
			minHealthPercent = std::numeric_limits<float>::infinity();
			Entity = nullptr;
		}
		
		if (drawType != 0 && EnemyTarget.ConfigID == 196) {
            if (EnemyTarget.myPos != Vector3::Zero() && EnemyTarget.enemyPos != Vector3::Zero()) {
                Vector3 EnemySC = Camera::get_main()->WorldToScreenPoint(EnemyTarget.enemyPos);

                // Kiểm tra xem EnemySC.z có lớn hơn 0 hay không 
                // Nếu lớn hơn 0, vị trí địch nằm trong tầm nhìn của camera
                if (EnemySC.Z > 0) {
                    // Tính toán vị trí tia vàng trên màn hình
                           }
            }
        }
}


	
	
	return _UpdateLogic(instance, delta);
}







//// HOOK

Tools::Hook((void *) (uintptr_t)IL2Cpp::Il2CppGetMethodOffset(OBFUSCATE("Project_d.dll"), OBFUSCATE("Assets.Scripts.GameLogic"), OBFUSCATE("SkillControlIndicator") , OBFUSCATE("GetUseSkillDirection"), 1), (void *) GetUseSkillDirection, (void **) &_GetUseSkillDirection);

Tools::Hook((void *) (uintptr_t)IL2Cpp::Il2CppGetMethodOffset(OBFUSCATE("Project_d.dll"), OBFUSCATE("Assets.Scripts.GameSystem"), OBFUSCATE("CSkillButtonManager") , OBFUSCATE("UpdateLogic"), 1), (void *) UpdateLogic, (void **) &_UpdateLogic);
 
 
 //// case
 OBFUSCATE("9_Toggle_Aim Elsu"),
            OBFUSCATE("10_RadioButton_Mục Tiêu Aim_%Máu Thấp Nhất,Máu Thấp Nhất,K.Cách Gần Nhất,Gần Tia Nhất"),
 
 
      case 9:
            AimSkill = boolean;
            break;
        case 10:
             switch (value) {
		     case 1:
		     aimType = 0;
			 break;
			 case 2:
		    aimType = 1;
			 break;
	        case 3:
		     aimType = 2;
			 break;
			 case 4:
		    aimType = 3;
			 break; 
				 
				 
			 }
             break;
  
  
  
 
 
 
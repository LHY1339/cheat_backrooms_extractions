#pragma once
#include "SDK/Engine_classes.hpp"

namespace SDK
{
    class ABP_KeyPadSuburbs_C final : public AActor
    {
    public:
        FPointerToUberGraphFrame UberGraphFrame;
        USpotLightComponent* SpotLight;
        UCameraComponent* Camera;
        UBoxComponent* Zero;
        UBoxComponent* Eight;
        UBoxComponent* Seven;
        UBoxComponent* Nine;
        UBoxComponent* Green;
        UBoxComponent* Red;
        UBoxComponent* Four;
        UBoxComponent* Six;
        UBoxComponent* Five;
        UBoxComponent* Three;
        UBoxComponent* Two;
        UBoxComponent* One;
        UWidgetComponent* Widget;
        UStaticMeshComponent* StaticMesh;
        USceneComponent* DefaultSceneRoot;
        TArray<int32> Code;
        bool IsEnabled;
        uint8 Pad_351[0x3];
        int32 ColorID;
        class ABP_GRID_C* GridRef;
        bool isInUse;
        uint8 Pad_361[0x7];
        APawn* UsingPawn;
    };

    class ABP_Computer_C final : public AActor
    {
    public:
        FPointerToUberGraphFrame UberGraphFrame;
        UStaticMeshComponent* KB3D_LAB_DeskLamp_A_Main;
        USpotLightComponent* SpotLight;
        UStaticMeshComponent* disk;
        UStaticMeshComponent* postit;
        UStaticMeshComponent* Mouse;
        UStaticMeshComponent* Tower;
        UStaticMeshComponent* Keyboard;
        UStaticMeshComponent* Monitor;
        USceneComponent* DefaultSceneRoot;
        float Timeline_NewTrack_0_5F9EFCE54C296C6A320762B7CDD1AC0E;
        ETimelineDirection Timeline__Direction_5F9EFCE54C296C6A320762B7CDD1AC0E;
        uint8 Pad_305[0x3];
        UTimelineComponent* Timeline;
        int32 FloppyType;
        uint8 Pad_314[0x4];
        UPDA_Item_C* DA_Floppy;
    };
}

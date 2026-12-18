#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "HamsterHUD.generated.h"

class UTexture2D;

UCLASS()
class WHACK_A_HAMSTER_API AHamsterHUD : public AHUD
{
    GENERATED_BODY()

public:
    virtual void BeginPlay() override;
    virtual void DrawHUD() override;
    void Click(FVector2D ScreenPosition);
    void TogglePause();

private:
    enum class EPage : uint8 { Menu, Play, Collection, Help, Result };
    EPage Page = EPage::Menu;

    int32 Score = 0;
    int32 Best = 0;
    int32 Seconds = 60;
    float RoundEnd = 0.f;
    float NextSpawn = 0.f;
    float PauseStartedAt = 0.f;

    bool bPaused = false;
    bool bSaveLoaded = false;
    bool bHamstersLoaded = false;

    bool bHamsterVisible[6] = {};
    bool bHamsterRare[6] = {};
    float HamsterHideAt[6] = {};

    UPROPERTY(Transient)
    TArray<TObjectPtr<UTexture2D>> HamsterTextures;

    void LoadHamsterTextures();
    void LoadBestScore();
    void SaveBestScore();
    void DrawFilledRect(float X, float Y, float Width, float Height, const FLinearColor& Color);
    void DrawTextCentered(const FString& Text, float CenterX, float Y, float Scale, const FLinearColor& Color);
    void DrawHamster(int32 Index, float X, float Y, float Width, float Height);
    void StartGame();
    void FinishGame();
};

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "HamsterPlayerController.generated.h"

UCLASS()
class WHACK_A_HAMSTER_API AHamsterPlayerController : public APlayerController
{
    GENERATED_BODY()

protected:
    virtual void BeginPlay() override;
    virtual void SetupInputComponent() override;

    void ClickMouse();
    void PauseGame();
};

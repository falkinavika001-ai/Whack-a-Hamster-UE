#include "HamsterPlayerController.h"

#include "HamsterHUD.h"
#include "InputCoreTypes.h"

void AHamsterPlayerController::BeginPlay()
{
    Super::BeginPlay();

    bShowMouseCursor = true;

    FInputModeGameAndUI InputMode;
    InputMode.SetHideCursorDuringCapture(false);
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    SetInputMode(InputMode);
}

void AHamsterPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    if (!InputComponent)
    {
        return;
    }

    InputComponent->BindKey(
        EKeys::LeftMouseButton,
        IE_Pressed,
        this,
        &AHamsterPlayerController::ClickMouse
    );

    InputComponent->BindKey(
        EKeys::Escape,
        IE_Pressed,
        this,
        &AHamsterPlayerController::PauseGame
    );
}

void AHamsterPlayerController::ClickMouse()
{
    float MouseX = 0.0f;
    float MouseY = 0.0f;

    if (GetMousePosition(MouseX, MouseY))
    {
        if (AHamsterHUD* HamsterHUD = Cast<AHamsterHUD>(MyHUD))
        {
            HamsterHUD->Click(FVector2D(MouseX, MouseY));
        }
    }
}

void AHamsterPlayerController::PauseGame()
{
    if (AHamsterHUD* HamsterHUD = Cast<AHamsterHUD>(MyHUD))
    {
        HamsterHUD->TogglePause();
    }
}

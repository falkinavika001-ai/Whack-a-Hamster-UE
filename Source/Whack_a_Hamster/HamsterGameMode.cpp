
#include "HamsterGameMode.h"
#include "HamsterHUD.h"
#include "HamsterPlayerController.h"

AHamsterGameMode::AHamsterGameMode()
{
    HUDClass = AHamsterHUD::StaticClass();
    PlayerControllerClass = AHamsterPlayerController::StaticClass();
}

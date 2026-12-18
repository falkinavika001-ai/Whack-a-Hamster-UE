
#include "HamsterHUD.h"

#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/Texture2D.h"
#include "ImageUtils.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/PlatformFileManager.h"

namespace
{
    const FLinearColor C_Background(0.99f, 0.91f, 0.82f, 1.f);
    const FLinearColor C_Cream(1.00f, 0.97f, 0.91f, 1.f);
    const FLinearColor C_Brown(0.29f, 0.16f, 0.13f, 1.f);
    const FLinearColor C_Pink(0.96f, 0.68f, 0.66f, 1.f);
    const FLinearColor C_Mauve(0.77f, 0.48f, 0.43f, 1.f);
    const FLinearColor C_Gold(1.00f, 0.76f, 0.27f, 1.f);
}

void AHamsterHUD::BeginPlay()
{
    Super::BeginPlay();
    LoadBestScore();
    LoadHamsterTextures();
}

void AHamsterHUD::LoadBestScore()
{
    if (bSaveLoaded) return;
    bSaveLoaded = true;

    FString SavedValue;
    const FString SavePath = FPaths::ProjectSavedDir() / TEXT("SaveGames/BestScore.txt");

    if (FFileHelper::LoadFileToString(SavedValue, *SavePath))
    {
        Best = FMath::Max(0, FCString::Atoi(*SavedValue));
    }
}

void AHamsterHUD::SaveBestScore()
{
    const FString SavePath = FPaths::ProjectSavedDir() / TEXT("SaveGames/BestScore.txt");

    IPlatformFile& PlatformFile = FPlatformFileManager::Get().GetPlatformFile();
    PlatformFile.CreateDirectoryTree(*FPaths::GetPath(SavePath));

    FFileHelper::SaveStringToFile(FString::FromInt(Best), *SavePath);
}

void AHamsterHUD::LoadHamsterTextures()
{
    if (bHamstersLoaded) return;
    bHamstersLoaded = true;

    HamsterTextures.SetNum(6);

    const TCHAR* FileNames[6] =
    {
        TEXT("hamster_0_golden.png"),
        TEXT("hamster_1_white.png"),
        TEXT("hamster_2_gray.png"),
        TEXT("hamster_3_patched.png"),
        TEXT("hamster_4_cream.png"),
        TEXT("hamster_5_rare_gold.png")
    };

    for (int32 Index = 0; Index < 6; ++Index)
    {
        const FString FilePath = FPaths::ProjectContentDir() / TEXT("Art/Hamsters") / FileNames[Index];

        if (FPaths::FileExists(FilePath))
        {
            TArray<uint8> ImageData;

            if (FFileHelper::LoadFileToArray(ImageData, *FilePath))
            {
                HamsterTextures[Index] = FImageUtils::ImportBufferAsTexture2D(ImageData);
            }
        }
    }
}

void AHamsterHUD::DrawFilledRect(float X, float Y, float Width, float Height, const FLinearColor& Color)
{
    if (!Canvas) return;

    FCanvasTileItem Tile(FVector2D(X, Y), FVector2D(Width, Height), Color);
    Tile.BlendMode = SE_BLEND_Translucent;
    Canvas->DrawItem(Tile);
}

void AHamsterHUD::DrawTextCentered(const FString& Text, float CenterX, float Y, float Scale, const FLinearColor& Color)
{
    if (!Canvas || !GEngine) return;

    Canvas->K2_DrawText(
        GEngine->GetLargeFont(),
        Text,
        FVector2D(CenterX, Y),
        FVector2D(Scale, Scale),
        Color,
        0.f,
        FLinearColor::Transparent,
        FVector2D::ZeroVector,
        true,
        false,
        false,
        FLinearColor::Transparent
    );
}

void AHamsterHUD::DrawHamster(int32 Index, float X, float Y, float Width, float Height)
{
    if (!Canvas || !HamsterTextures.IsValidIndex(Index) || !HamsterTextures[Index]) return;

    FCanvasTileItem Tile(
        FVector2D(X, Y),
        HamsterTextures[Index]->GetResource(),
        FVector2D(Width, Height),
        FLinearColor::White
    );

    Tile.BlendMode = SE_BLEND_Translucent;
    Canvas->DrawItem(Tile);
}

void AHamsterHUD::StartGame()
{
    Score = 0;
    Seconds = 60;
    bPaused = false;
    RoundEnd = GetWorld()->GetTimeSeconds() + 60.f;
    NextSpawn = 0.f;

    for (int32 Index = 0; Index < 6; ++Index)
    {
        bHamsterVisible[Index] = false;
        bHamsterRare[Index] = false;
        HamsterHideAt[Index] = 0.f;
    }

    Page = EPage::Play;
}

void AHamsterHUD::FinishGame()
{
    Best = FMath::Max(Best, Score);
    SaveBestScore();

    bPaused = false;
    Page = EPage::Result;
}

void AHamsterHUD::TogglePause()
{
    if (Page != EPage::Play || !GetWorld()) return;

    const float Now = GetWorld()->GetTimeSeconds();

    if (!bPaused)
    {
        bPaused = true;
        PauseStartedAt = Now;
    }
    else
    {
        const float PausedDuration = Now - PauseStartedAt;

        RoundEnd += PausedDuration;
        NextSpawn += PausedDuration;

        for (int32 Index = 0; Index < 6; ++Index)
        {
            if (bHamsterVisible[Index])
            {
                HamsterHideAt[Index] += PausedDuration;
            }
        }

        bPaused = false;
    }
}

void AHamsterHUD::DrawHUD()
{
    Super::DrawHUD();

    if (!Canvas || !GetWorld()) return;

    const float W = Canvas->SizeX;
    const float H = Canvas->SizeY;
    const float Now = GetWorld()->GetTimeSeconds();

    // Background
    DrawFilledRect(0.f, 0.f, W, H, C_Background);

    // Header
    DrawFilledRect(0.f, 0.f, W, H * 0.12f, FLinearColor(1.f, 0.96f, 0.90f, 1.f));
    DrawTextCentered(TEXT("WHACK-A-HAMSTER"), W * 0.5f, H * 0.045f, 1.15f, C_Brown);

    // Main menu
    if (Page == EPage::Menu)
    {
        DrawFilledRect(W * 0.18f, H * 0.16f, W * 0.64f, H * 0.75f, FLinearColor(1.f, 0.97f, 0.92f, 1.f));

        DrawTextCentered(TEXT("A tiny game full of fluffy friends"), W * 0.5f, H * 0.22f, 0.68f, C_Mauve);

        DrawHamster(0, W * 0.25f, H * 0.28f, W * 0.15f, H * 0.25f);
        DrawHamster(5, W * 0.60f, H * 0.28f, W * 0.15f, H * 0.25f);

        DrawFilledRect(W * 0.32f, H * 0.54f, W * 0.36f, H * 0.085f, C_Mauve);
        DrawTextCentered(TEXT("START GAME"), W * 0.5f, H * 0.562f, 0.72f, FLinearColor::White);

        DrawFilledRect(W * 0.32f, H * 0.65f, W * 0.36f, H * 0.075f, FLinearColor(0.96f, 0.78f, 0.70f, 1.f));
        DrawTextCentered(TEXT("HAMSTER COLLECTION"), W * 0.5f, H * 0.669f, 0.56f, C_Brown);

        DrawFilledRect(W * 0.32f, H * 0.75f, W * 0.36f, H * 0.07f, FLinearColor(0.98f, 0.86f, 0.70f, 1.f));
        DrawTextCentered(TEXT("HOW TO PLAY"), W * 0.5f, H * 0.767f, 0.52f, C_Brown);

        DrawTextCentered(FString::Printf(TEXT("BEST SCORE: %d"), Best), W * 0.5f, H * 0.865f, 0.52f, C_Brown);

        return;
    }

    // Collection
    if (Page == EPage::Collection)
    {
        DrawTextCentered(TEXT("HAMSTER COLLECTION"), W * 0.5f, H * 0.15f, 0.90f, C_Brown);

        const TCHAR* Names[6] =
        {
            TEXT("Honey"), TEXT("Snow"), TEXT("Ash"),
            TEXT("Cookie"), TEXT("Cream"), TEXT("Golden Star")
        };

        const int32 Points[6] = { 1, 1, 1, 1, 1, 3 };

        for (int32 Index = 0; Index < 6; ++Index)
        {
            const float X = W * 0.15f + (Index % 3) * W * 0.235f;
            const float Y = H * 0.25f + (Index / 3) * H * 0.32f;

            DrawFilledRect(X, Y, W * 0.19f, H * 0.27f, FLinearColor(1.f, 0.97f, 0.92f, 1.f));

            DrawHamster(Index, X + W * 0.025f, Y + H * 0.005f, W * 0.14f, H * 0.19f);

            DrawTextCentered(FString(Names[Index]), X + W * 0.095f, Y + H * 0.205f, 0.46f, C_Brown);

            DrawTextCentered(
                FString::Printf(TEXT("+%d POINT"), Points[Index]),
                X + W * 0.095f,
                Y + H * 0.235f,
                0.37f,
                C_Mauve
            );
        }

        DrawFilledRect(W * 0.37f, H * 0.91f, W * 0.26f, H * 0.06f, C_Mauve);
        DrawTextCentered(TEXT("BACK TO MENU"), W * 0.5f, H * 0.922f, 0.48f, FLinearColor::White);

        return;
    }

    // Help
    if (Page == EPage::Help)
    {
        DrawTextCentered(TEXT("HOW TO PLAY"), W * 0.5f, H * 0.20f, 0.95f, C_Brown);
        DrawTextCentered(TEXT("Click the hamsters before they hide."), W * 0.5f, H * 0.38f, 0.62f, C_Brown);
        DrawTextCentered(TEXT("Normal hamster: +1 point"), W * 0.5f, H * 0.48f, 0.58f, C_Brown);
        DrawTextCentered(TEXT("Rare golden hamster: +3 points"), W * 0.5f, H * 0.56f, 0.58f, C_Brown);
        DrawTextCentered(TEXT("You have 60 seconds. Good luck!"), W * 0.5f, H * 0.66f, 0.58f, C_Brown);

        DrawFilledRect(W * 0.37f, H * 0.80f, W * 0.26f, H * 0.07f, C_Mauve);
        DrawTextCentered(TEXT("BACK TO MENU"), W * 0.5f, H * 0.817f, 0.48f, FLinearColor::White);

        return;
    }

    // Result screen
    if (Page == EPage::Result)
    {
        DrawFilledRect(W * 0.22f, H * 0.22f, W * 0.56f, H * 0.58f, FLinearColor(1.f, 0.97f, 0.92f, 1.f));

        DrawTextCentered(TEXT("TIME IS UP!"), W * 0.5f, H * 0.31f, 1.05f, C_Brown);
        DrawTextCentered(FString::Printf(TEXT("YOUR SCORE: %d"), Score), W * 0.5f, H * 0.45f, 0.82f, C_Mauve);
        DrawTextCentered(FString::Printf(TEXT("BEST SCORE: %d"), Best), W * 0.5f, H * 0.54f, 0.66f, C_Brown);

        DrawFilledRect(W * 0.34f, H * 0.66f, W * 0.32f, H * 0.085f, C_Mauve);
        DrawTextCentered(TEXT("BACK TO MENU"), W * 0.5f, H * 0.685f, 0.60f, FLinearColor::White);

        return;
    }

    // Gameplay
    if (!bPaused)
    {
        Seconds = FMath::Max(0, FMath::CeilToInt(RoundEnd - Now));

        if (Seconds <= 0)
        {
            FinishGame();
            return;
        }

        if (Now >= NextSpawn)
        {
            int32 Index = FMath::RandRange(0, 5);

            bHamsterVisible[Index] = true;
            bHamsterRare[Index] = (FMath::FRand() < 0.09f);

            HamsterHideAt[Index] = Now + (bHamsterRare[Index] ? 0.95f : 1.25f);

            NextSpawn = Now + 0.62f;
        }
    }

    // Score / timer / best
    DrawFilledRect(W * 0.08f, H * 0.14f, W * 0.84f, H * 0.11f, FLinearColor(1.f, 0.97f, 0.92f, 1.f));

    DrawTextCentered(FString::Printf(TEXT("SCORE  %d"), Score), W * 0.25f, H * 0.175f, 0.70f, C_Brown);
    DrawTextCentered(FString::Printf(TEXT("TIME  %d"), Seconds), W * 0.50f, H * 0.175f, 0.70f, C_Brown);
    DrawTextCentered(FString::Printf(TEXT("BEST  %d"), Best), W * 0.75f, H * 0.175f, 0.70f, C_Brown);

    // Hamster holes
    const float CellW = W * 0.21f;
    const float CellH = H * 0.28f;

    for (int32 Index = 0; Index < 6; ++Index)
    {
        const float X = W * 0.145f + (Index % 3) * W * 0.255f;
        const float Y = H * 0.32f + (Index / 3) * H * 0.31f;

        DrawFilledRect(X, Y, CellW, CellH, FLinearColor(1.f, 0.97f, 0.92f, 1.f));

        DrawFilledRect(
            X + CellW * 0.10f,
            Y + CellH * 0.68f,
            CellW * 0.80f,
            CellH * 0.19f,
            FLinearColor(0.50f, 0.30f, 0.25f, 1.f)
        );

        DrawFilledRect(
            X + CellW * 0.16f,
            Y + CellH * 0.70f,
            CellW * 0.68f,
            CellH * 0.13f,
            FLinearColor(0.20f, 0.11f, 0.10f, 1.f)
        );

        if (bHamsterVisible[Index] && Now >= HamsterHideAt[Index])
        {
            bHamsterVisible[Index] = false;
        }

        if (bHamsterVisible[Index])
        {
            const int32 TextureIndex = bHamsterRare[Index] ? 5 : Index % 5;

            DrawHamster(
                TextureIndex,
                X + CellW * 0.13f,
                Y + CellH * 0.06f,
                CellW * 0.74f,
                CellH * 0.77f
            );
        }
    }

    DrawTextCentered(TEXT("CLICK THE HAMSTERS!     ESC = PAUSE"), W * 0.5f, H * 0.94f, 0.42f, C_Mauve);

    // Pause overlay
    if (bPaused)
    {
        DrawFilledRect(
            W * 0.25f,
            H * 0.35f,
            W * 0.50f,
            H * 0.28f,
            FLinearColor(1.f, 0.97f, 0.92f, 0.96f)
        );

        DrawTextCentered(TEXT("PAUSED"), W * 0.5f, H * 0.42f, 1.0f, C_Brown);
        DrawTextCentered(TEXT("Press ESC to continue"), W * 0.5f, H * 0.53f, 0.58f, C_Mauve);
    }
}

void AHamsterHUD::Click(FVector2D P)
{
    // Canvas is only valid while DrawHUD() is executing.
    // Mouse clicks arrive outside that function, so obtain viewport dimensions.

    if (!GetWorld()) return;

    // FIX: GetViewportSize requires int32 references, not float references.
    int32 W = 0;
    int32 H = 0;

    if (APlayerController* PlayerController = GetOwningPlayerController())
    {
        PlayerController->GetViewportSize(W, H);
    }

    if (W <= 0 || H <= 0)
    {
        return;
    }

    if (Page == EPage::Menu)
    {
        if (P.X > W * 0.30f && P.X < W * 0.70f &&
            P.Y > H * 0.53f && P.Y < H * 0.64f)
        {
            StartGame();
        }
        else if (P.X > W * 0.30f && P.X < W * 0.70f &&
                 P.Y > H * 0.64f && P.Y < H * 0.74f)
        {
            Page = EPage::Collection;
        }
        else if (P.X > W * 0.30f && P.X < W * 0.70f &&
                 P.Y > H * 0.74f && P.Y < H * 0.83f)
        {
            Page = EPage::Help;
        }

        return;
    }

    if (Page == EPage::Collection || Page == EPage::Help || Page == EPage::Result)
    {
        Page = EPage::Menu;
        return;
    }

    if (Page == EPage::Play && !bPaused)
    {
        const float CellW = W * 0.21f;
        const float CellH = H * 0.28f;

        for (int32 Index = 0; Index < 6; ++Index)
        {
            const float X = W * 0.145f + (Index % 3) * W * 0.255f;
            const float Y = H * 0.32f + (Index / 3) * H * 0.31f;

            if (bHamsterVisible[Index] &&
                P.X >= X && P.X <= X + CellW &&
                P.Y >= Y && P.Y <= Y + CellH * 0.88f &&
                GetWorld()->GetTimeSeconds() < HamsterHideAt[Index])
            {
                Score += bHamsterRare[Index] ? 3 : 1;
                bHamsterVisible[Index] = false;
                break;
            }
        }
    }
}

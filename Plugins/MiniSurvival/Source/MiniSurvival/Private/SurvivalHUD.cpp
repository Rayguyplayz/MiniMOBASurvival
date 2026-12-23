#include "SurvivalHUD.h"
#include "SurvivalHero.h"
#include "SurvivalMonster.h"
#include "SurvivalGameMode.h"
#include "SurvivalPlayerController.h"
#include "Engine/Canvas.h"
#include "Engine/Engine.h"
#include "Engine/World.h"
#include "EngineUtils.h"
#include "GameFramework/PlayerController.h"

void ASurvivalHUD::DrawHUD()
{
    Super::DrawHUD();
    if (!Canvas || !PlayerOwner) return;
    const ASurvivalHero* Hero = Cast<ASurvivalHero>(PlayerOwner->GetPawn());
    if (!Hero || !Hero->Attributes) return;
    const ASurvivalGameMode* Mode = GetWorld()->GetAuthGameMode<ASurvivalGameMode>();
    const USurvivalAttributes* A = Hero->Attributes;
    const float SW = Canvas->SizeX;
    const float SH = Canvas->SizeY;
    const float S = FMath::Clamp(SW / 1280.f, .64f, 1.5f);
    const FLinearColor Panel(.015f, .04f, .055f, .91f);
    const FLinearColor Track(.09f, .13f, .15f, .96f);
    const FLinearColor Light(.9f, .96f, 1.f, 1.f);
    const FLinearColor Muted(.58f, .70f, .77f, 1.f);
    const FLinearColor Green(.14f, .78f, .46f, 1.f);
    const FLinearColor Blue(.13f, .49f, .91f, 1.f);
    const FLinearColor Gold(1.f, .78f, .26f, 1.f);
    const auto Rect = [this, S](FLinearColor Color, float X, float Y, float W, float H)
    { DrawRect(Color, X, Y, W*S, H*S); };
    const auto Text = [this, S](const FString& T, FLinearColor Color, float X, float Y, float Scale=1.f)
    { DrawText(T, Color, X, Y, GEngine ? GEngine->GetSmallFont() : nullptr, Scale*S, false); };
    const auto Bar = [&Rect, S, Track](float X, float Y, float W, float H, float Fraction, FLinearColor Fill)
    {
        Rect(Track, X, Y, W, H);
        Rect(Fill, X, Y, W*FMath::Clamp(Fraction, 0.f, 1.f), H);
    };

    // Upper-left match state.
    const int32 Seconds = Mode ? FMath::FloorToInt(Mode->SurvivalSeconds()) : 0;
    const float MX = 16.f*S, MY = 16.f*S;
    Rect(Panel, MX, MY, 270, 89);
    Rect(Gold, MX, MY, 270, 2);
    Text(FString::Printf(TEXT("WAVE  %02d"), Mode ? Mode->WaveNumber : 0), Gold, MX+12*S, MY+10*S, 1.25f);
    Text(FString::Printf(TEXT("%02d:%02d"), Seconds/60, Seconds%60), Light, MX+190*S, MY+10*S, 1.2f);
    Text(FString::Printf(TEXT("KILLS  %d    ALIVE  %d"), Hero->Kills, Mode ? Mode->AliveMonsters() : 0),
        Light, MX+12*S, MY+38*S);
    Text(FString::Printf(TEXT("Next wave in %ds"), Mode ? FMath::CeilToInt(Mode->SecondsToNextWave()) : 0),
        Muted, MX+12*S, MY+59*S, .95f);
    if (Mode && !Mode->SpawnWarning.IsEmpty())
        Text(Mode->SpawnWarning, Gold, MX+2*S, MY+96*S, .95f);

    // Bottom center: level, HP, MP, XP and ability slots.
    const float X = SW*.5f - 220.f*S, Y = SH - 157.f*S;
    Rect(Panel, X, Y, 440, 141);
    Rect(Gold, X, Y, 440, 2);
    Text(FString::Printf(TEXT("LEVEL  %d"), Hero->Level), Gold, X+12*S, Y+9*S);
    Text(FString::Printf(TEXT("XP %d / %d"), Hero->XP, Hero->XPRequired()), Muted, X+310*S, Y+9*S, .9f);
    Bar(X+12*S, Y+28*S, 416, 5, float(Hero->XP)/float(Hero->XPRequired()), Gold);
    Bar(X+12*S, Y+40*S, 416, 20, A->HealthFraction(), Green);
    Text(FString::Printf(TEXT("HP   %.0f / %.0f"), A->Health, A->Stats.MaxHealth), Light, X+19*S, Y+42*S);
    Bar(X+12*S, Y+65*S, 416, 16, A->ManaFraction(), Blue);
    Text(FString::Printf(TEXT("MP   %.0f / %.0f"), A->Mana, A->Stats.MaxMana), Light, X+19*S, Y+65*S, .9f);

    const TCHAR* Keys[] = {TEXT("Q"), TEXT("W"), TEXT("E"), TEXT("R")};
    for (int32 i = 0; i < 4; ++i)
    {
        const float SX = X+(12+i*105.f)*S, SY = Y+89*S;
        const bool bExists = Hero->Abilities.IsValidIndex(i);
        const float CD = Hero->CooldownRemaining(i);
        const float ArmedTime = i == 0 ? Hero->EmpoweredAttackRemaining() : 0.f;
        const bool bArmed = ArmedTime > 0.f;
        const bool bReady = bExists && !bArmed && CD <= 0.f && A->Mana >= Hero->Abilities[i].ManaCost;
        Rect(bArmed ? FLinearColor(.24f,.18f,.045f,.98f) : (bReady ? FLinearColor(.10f,.20f,.25f,.98f) : Track), SX, SY, 101, 44);
        if (bArmed) Rect(Gold, SX, SY, 101, 2);
        Text(Keys[i], (bArmed || bReady) ? Gold : Muted, SX+5*S, SY+3*S, 1.15f);
        if (bExists)
        {
            Text(Hero->Abilities[i].Name, Light, SX+4*S, SY+17*S, .84f);
            const FString Status = bArmed ? FString::Printf(TEXT("ARMED %.1fs"), ArmedTime) :
                (CD > 0.f ? FString::Printf(TEXT("%.1fs"), CD) : FString::Printf(TEXT("%.0f MP"), Hero->Abilities[i].ManaCost));
            Text(Status, (bArmed || CD > 0.f) ? Gold : Muted, SX+4*S, SY+29*S, .75f);
        }
    }

    Text(TEXT("RMB move / target   |   S stop"), Muted, X+4*S, Y-17*S, .85f);
    if (GetWorld()->GetTimeSeconds() < Hero->NoticeUntil)
        Text(Hero->CombatNotice, Gold, X+12*S, Y-38*S, 1.1f);

    // Living monsters get a small projected health bar.
    const ASurvivalPlayerController* PC = Cast<ASurvivalPlayerController>(PlayerOwner);
    for (TActorIterator<ASurvivalMonster> It(GetWorld()); It; ++It)
    {
        ASurvivalMonster* Enemy = *It;
        if (!Enemy->IsAlive() || FVector::DistSquared2D(Enemy->GetActorLocation(), Hero->GetActorLocation()) > FMath::Square(2600.f))
            continue;
        FVector2D Screen;
        if (!PlayerOwner->ProjectWorldLocationToScreen(Enemy->GetActorLocation()+FVector(0.f,0.f,105.f), Screen, false)) continue;
        if (Screen.X < 0 || Screen.X > SW || Screen.Y < 0 || Screen.Y > SH) continue;
        if (PC && PC->GetAttackTarget() == Enemy) Rect(Gold, Screen.X-28*S, Screen.Y-2*S, 56, 9);
        Bar(Screen.X-26*S, Screen.Y, 52, 5, Enemy->Attributes->HealthFraction(), FLinearColor(.9f,.20f,.20f,1.f));
    }

    if (!Hero->IsAlive())
    {
        DrawRect(FLinearColor(0.f,0.f,0.f,.58f), 0, 0, SW, SH);
        const float EX=SW*.5f-160*S, EY=SH*.5f-75*S;
        Rect(Panel, EX,EY,320,150);
        Rect(Gold, EX,EY,320,3);
        Text(TEXT("SURVIVAL ENDED"), Gold, EX+20*S,EY+16*S,1.65f);
        Text(FString::Printf(TEXT("Time %02d:%02d    Kills %d"), Seconds/60, Seconds%60, Hero->Kills), Light, EX+20*S,EY+56*S,1.2f);
        Text(FString::Printf(TEXT("Level %d   |   Wave %d"),Hero->Level, Mode?Mode->WaveNumber:0), Light, EX+20*S,EY+83*S);
        Text(TEXT("Press ENTER to restart"), Gold, EX+20*S,EY+117*S,1.1f);
    }
}

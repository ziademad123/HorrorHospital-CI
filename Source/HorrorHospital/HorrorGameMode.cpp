// HorrorGameMode.cpp

#include "HorrorGameMode.h"
#include "HorrorPlayerCharacter.h"

AHorrorGameMode::AHorrorGameMode()
{
	DefaultPawnClass = AHorrorPlayerCharacter::StaticClass();
}

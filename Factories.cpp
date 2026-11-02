#include "Factories.h"
#include "Units_Role.h"

std::unique_ptr<Unit> AnimalFactory::createUnit(UnitRole type, int x, int y) {
	switch (type) {
		case UnitRole::Wolf :
			return std::make_unique<Wolf>(x, y);
		case UnitRole::Bear :
			return std::make_unique<Bear>(x, y);
		default: return nullptr;
	}
}

std::unique_ptr<Unit> UndeadFactory::createUnit(UnitRole type, int x, int y) {
	switch (type) {
	case UnitRole::Zombie:
		return std::make_unique<Zombie>(x, y);
	case UnitRole::Skeleton:
		return std::make_unique<Skeleton>(x, y);
	default: return nullptr;
	}
}

std::unique_ptr<Unit> HumanFactory::createUnit(UnitRole type, int x, int y) {
	switch (type) {
		case UnitRole::Swordsman :
			return std::make_unique<Swordsman>(x, y);
		case UnitRole::Archer :
			return std::make_unique<Archer>(x, y);
		default: return nullptr;
	}
}
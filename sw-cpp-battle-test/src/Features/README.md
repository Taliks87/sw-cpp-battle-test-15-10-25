`Feature` — это директория для реализации игровых фичей.
- Здесь разработчики размещают код юнитов и их поведение, используя возможности, предоставленные `Core`.

## Структура

- `ActionIds.hpp` — константы идентификаторов действий (`action_id::Move`, `MeleeAttack`, `RangedAttack`).
- `InteractionKinds.hpp` — константы видов взаимодействия (`interaction_kind::Melee`, `Ranged`, `Support`, `Area`).
- `Common/` — переиспользуемые действия: `MeleeAttack`, `RangedAttack`, `applyDamage`.
- `March/` — команда `MARCH`, компонент `MarchTarget`, действие `MoveToMarchTarget`.
- `Swordsman/`, `Hunter/` — юниты: обработчик команды `SPAWN_*` собирает сущность из компонентов и действий.
- `Energy/` — энергия и цена действий (см. ниже).
- `Modules.cpp` — единый список включённых фич.

## Как включить или отключить фичу

Каждая фича — это `core::IModule`. Модули перечислены в `makeEnabledModules()` в `Modules.cpp`. Чтобы отключить фичу, достаточно удалить или закомментировать одну строку. Команды отключённого юнита парсер перестанет понимать (`Unknown command`).

## Как добавить юнита

1. Если юниту нужна новая команда `SPAWN_X`, описать её в `IO/Commands`.
2. Создать папку `Features/X/` с `XModule : core::IModule`. В `install` зарегистрировать обработчик команды:

```cpp
core::Entity& unit = simulation.spawn({
	.id = command.unitId,
	.unitType = "Tower",
	.cell = {x, y},
	.occupiesCell = true});
unit.add<core::Health>(command.hp);
// без core::Movement юнит статичен
unit.add<core::Behaviour>()
	.add<RangedAttack>(RangedAttack::Params{
		.damage = command.power,
		.minRange = 2,
		.maxRange = 5});
```

3. Добавить модуль в `Modules.cpp`.

Новое действие — это класс, реализующий `core::IAction`. Новое правило взаимодействия (например, «ворона нельзя бить в ближнем бою») — это `core::ITargetRule`, который модуль регистрирует через `context.simulation.addTargetRule(...)`. Сравнение идёт по `interaction.kind` и константам из `InteractionKinds.hpp`.

## Энергия

`EnergyModule` добавляет guard и восстановление в начале хода. Юнит получает энергию через `withEnergy`:

```cpp
withEnergy(
	unit,
	Energy{.current = 10, .max = 10, .regenPerTurn = 2},
	EnergyCosts{{{std::string{action_id::RangedAttack}, 4}}});
```

Идентификаторы действий — в `Features/ActionIds.hpp`. Новое действие добавляет константу туда (или рядом со своим модулем) и возвращает её из `IAction::id()`; Core менять не нужно.

- Цена берётся по `IAction::id()`, действия без цены бесплатны.
- Если энергии не хватает, действие пропускается, и юнит пробует следующее действие из своего списка.
- Юниты без компонента `Energy` модуль не затрагивает. Если модуль отключён, энергия игнорируется.

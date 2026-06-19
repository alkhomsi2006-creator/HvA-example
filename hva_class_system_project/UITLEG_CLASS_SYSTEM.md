# Uitleg class system, Enter the HVA

Dit class system volgt het klassendiagram. De code is opgezet zoals in systeemarchitectuur wordt uitgelegd, dus met classes, inheritance, association en constructors.

## 1. Waarom classes?

Een class bundelt data en functies. In de practicum handleiding wordt uitgelegd dat een class eigenlijk een struct met functies is. Daarom krijgt elke blok uit het klassendiagram een eigen `.h` en `.cpp` bestand.

Voorbeeld:

```cpp
class Position : public Physics {
private:
    int x;
    int y;
public:
    void setPosition(int newX, int newY);
};
```

## 2. Inheritance, is een relatie

Inheritance betekent dat een class een soort is van een andere class.

In ons spel:

- `Player` is een `Animate`.
- `Enemy` is een `Animate`.
- `Animate` is een `Objects`.
- `Weapon` is een `Inanimate`.
- `Wall` is een `Inanimate`.
- `Movement`, `Position` en `Collision` zijn `Physics`.

Voorbeeld uit onze code:

```cpp
class Player : public Animate {
public:
    void move(Movement& movement, const char direction);
};
```

Dit lijkt op het voorbeeld uit de les waar `SintBernard : public Dog` wordt gebruikt.

## 3. Association, heeft een relatie

Association betekent dat een class een andere class gebruikt.

In ons spel:

- `Game` heeft een `Map`.
- `Game` heeft een `Player`.
- `Game` gebruikt `Movement` en `Collision`.
- `Map` bevat een lijst met `Objects`.

Voorbeeld:

```cpp
class Game {
private:
    Map map;
    Player player;
    Movement movement;
    Collision collision;
};
```

## 4. Constructors

Een constructor wordt uitgevoerd als je een object aanmaakt. Wij gebruiken constructors om startwaarden te zetten.

Voorbeeld:

```cpp
Player::Player() : Animate(100, 100, 30, 30, 100, 10) {}
```

Hier krijgt de speler direct een positie, grootte, health en damage.

## 5. Linker knop fix

De linker knop ging niet goed door fouten in de event classes.

Aangepast:

- `ButtonPressEvent.h` gebruikte de verkeerde event id.
- `ButtonReleaseEvent.h` gebruikte de verkeerde event id.
- In `ButtonPressEvent.h` stond `ButtonPresEvent` in plaats van `ButtonPressEvent`.

Daarna is in `Panel::ButtonPressed()` de linker knop gekoppeld aan `m_game.movePlayer('L')`.

```cpp
if (buttonIndex == 1 || (buttonIndex & 0x01)) {
    m_game.movePlayer('L');
}
```

Deze check werkt voor knopnummer 1 en voor bitmask waarde 0x01.

## 6. Hoe uitleggen tijdens presentatie

Zeg dit:

Onze game bestaat uit drie hoofdonderdelen. `Game` bestuurt het spel. `Map` bewaart de kamer en objecten. `Physics` is de basis voor bewegen, positie en collision. Levende objecten zoals `Player` en `Enemy` erven van `Animate`. Niet levende objecten zoals `Weapon` en `Wall` erven van `Inanimate`. Hierdoor lijkt de code op het klassendiagram en blijft elke class verantwoordelijk voor één taak.


# Design patterns

The patterns of *Game Programming Patterns*, by Robert Nystrom, summarised
for the engine. The book inspires this page:
[gameprogrammingpatterns.com](https://gameprogrammingpatterns.com/) has the
full discussion of each pattern, linked from its section. The text and the
examples here are written for the engine, in C++23, with the names of
[naming.md](naming.md); the examples leave out their includes.

A pattern is used when its problem is the one at hand; otherwise the
simplest solution wins.

## Design patterns revisited

### Command

**Problem.** An input, an AI decision or a network message triggers an
action, and the code that decides is welded to the code that acts: no
remapping, no undo, no replay.

**Solution.** The request becomes an object with `execute()`, and `undo()`
when needed. The code that decides creates commands; another part runs them,
stores them or sends them.

```cpp
struct Unit
{
    float x = 0.0F;
};

class ICommand
{
public:
    virtual ~ICommand()              = default;
    virtual void execute(Unit &unit) = 0;
    virtual void undo(Unit &unit)    = 0;
};

class MoveCommand final : public ICommand
{
public:
    explicit MoveCommand(float delta) : m_delta(delta)
    {
    }

    void execute(Unit &unit) override
    {
        unit.x += m_delta;
    }

    void undo(Unit &unit) override
    {
        unit.x -= m_delta;
    }

private:
    float m_delta;
};
```

**Limits.** One class per action adds up: a command without state or undo is
a plain function. Undo requires each command to keep what it changed.

[Chapter](https://gameprogrammingpatterns.com/command.html)

### Flyweight

**Problem.** Thousands of objects, such as the trees of a forest or the
tiles of a map, repeat the same heavy data: memory and cache are wasted on
copies.

**Solution.** The shared data moves to one object per kind; each instance
keeps only its own state and a reference to that shared object.

```cpp
struct TreeModel  // one per kind of tree
{
    std::string mesh;
    std::string bark;
};

struct Tree  // one per tree in the world
{
    const TreeModel *model  = nullptr;
    float            x      = 0.0F;
    float            y      = 0.0F;
    float            height = 0.0F;
};
```

**Limits.** The shared part must not change per instance. Each access goes
through one more indirection.

[Chapter](https://gameprogrammingpatterns.com/flyweight.html)

### Observer

**Problem.** A system must learn that something happened in another, such as
an achievement unlocked when the hero falls off a bridge, without the two
knowing each other.

**Solution.** The subject keeps a list of observers and notifies them; the
observers register themselves. In the engine, the logger's sinks (`ISink`,
`addSink()`) are observers.

```cpp
enum class EEvent { EntityFell, LevelCompleted };

class IObserver
{
public:
    virtual ~IObserver()                = default;
    virtual void onNotify(EEvent event) = 0;
};

class Subject
{
public:
    void addObserver(IObserver &observer)
    {
        m_observers.push_back(&observer);
    }

    void removeObserver(IObserver &observer)
    {
        std::erase(m_observers, &observer);
    }

    void notify(EEvent event) const
    {
        for (IObserver *observer : m_observers)
        {
            observer->onNotify(event);
        }
    }

private:
    std::vector<IObserver *> m_observers;
};
```

**Limits.** Notification is synchronous: a slow observer blocks the subject
(see [Event Queue](#event-queue)). An observer destroyed while registered
leaves a dangling pointer. Overused, it hides the flow of the program.

[Chapter](https://gameprogrammingpatterns.com/observer.html)

### Prototype

**Problem.** Many similar objects are created, such as the monsters of a
level, and one creation class per kind multiplies the code.

**Solution.** A new object is made by copying a configured one. In a game it
is mostly data: a definition starts from another one and overrides some of
its fields.

```cpp
struct MonsterStats
{
    std::string name;
    int         health = 0;
    float       speed  = 0.0F;
};

MonsterStats makeVariant(const MonsterStats &prototype, std::string name, int health)
{
    MonsterStats variant = prototype;  // the prototype gives the defaults
    variant.name         = std::move(name);
    variant.health       = health;
    return variant;
}
```

**Limits.** A hierarchy of virtual `clone()` functions rarely pays in C++,
where a value is copied as is. The pattern shines in the content files, as a
chain of definitions.

[Chapter](https://gameprogrammingpatterns.com/prototype.html)

### Singleton

**Problem.** A service with one instance and global access, such as audio,
logging or the file system, is tempting to write as a singleton.

**Solution.** Avoid it: a singleton is a global variable with hidden
dependencies, an initialisation at an unknown moment and shared state across
threads. Pass the object to the code that uses it, get it from an owner that
already exists, or use a [Service Locator](#service-locator).

```cpp
class AudioSystem
{
public:
    void play(std::string_view sound);
};

// Rather than AudioSystem::instance().play() deep inside the code:
void onLevelUp(AudioSystem &audio)
{
    audio.play("level_up");
}
```

**Limits.** State that is truly unique to the process can stay a
function-local static hidden behind free functions, like the dispatcher of
the engine's logger.

[Chapter](https://gameprogrammingpatterns.com/singleton.html)

### State

**Problem.** Behaviour depends on a mode, such as standing, jumping or
ducking, and boolean flags with nested conditions grow into bugs, such as
jumping while ducking.

**Solution.** One state per mode, which handles the input and the update of
that mode; the owner delegates to the current state and switches to the
next. In C++, a `std::variant` of states is a compact finite state machine.

```cpp
struct Standing
{
};

struct Jumping
{
    float timeInAir = 0.0F;
};

struct Ducking
{
};

using HeroState = std::variant<Standing, Jumping, Ducking>;

enum class EInput { PressJump, PressDown, ReleaseDown };

HeroState handleInput(const HeroState &state, EInput input)
{
    if (std::holds_alternative<Standing>(state))
    {
        if (input == EInput::PressJump)
        {
            return Jumping{};
        }
        if (input == EInput::PressDown)
        {
            return Ducking{};
        }
    }
    else if (std::holds_alternative<Ducking>(state) && input == EInput::ReleaseDown)
    {
        return Standing{};
    }
    return state;  // a jump ignores the input
}
```

**Limits.** A few modes fit in a `switch`. A finite state machine has one
state at a time: concurrent modes take two machines, and returning to the
previous state takes a stack of states (pushdown automaton).

[Chapter](https://gameprogrammingpatterns.com/state.html)

## Sequencing patterns

### Double Buffer

**Problem.** State read while it is being written shows a half-updated
result: a torn frame, or entities reacting to neighbours already updated in
the same frame.

**Solution.** Two buffers: the current one is read, the next one is written,
and they are swapped at a defined moment. In the engine, the swapchain of
`render` is this pattern with more images.

```cpp
template <typename TValue>
class DoubleBuffer
{
public:
    const TValue &current() const
    {
        return m_buffers.at(m_current);
    }

    TValue &next()
    {
        return m_buffers.at(1 - m_current);
    }

    void swap()
    {
        m_current = 1 - m_current;
    }

private:
    std::array<TValue, 2> m_buffers{};
    std::size_t           m_current = 0;
};
```

**Limits.** The data takes twice the memory. The swap must be cheap: it
exchanges indices or pointers, never copies the buffers.

[Chapter](https://gameprogrammingpatterns.com/double-buffer.html)

### Game Loop

**Problem.** The game must run at the same speed on every machine, read the
input without blocking, and render as often as possible.

**Solution.** A loop that reads the input, updates the game and renders it,
with the game time separated from the real time: the update takes fixed
steps, and the rendering interpolates between them. In the engine, the loop
belongs to `runtime`.

```cpp
class IGame
{
public:
    virtual ~IGame()                     = default;
    virtual bool isRunning() const       = 0;
    virtual void processInput()          = 0;
    virtual void update(double seconds)  = 0;
    virtual void render(double fraction) = 0;
};

constexpr double kStepSeconds = 1.0 / 60.0;

void run(IGame &game)
{
    using Clock     = std::chrono::steady_clock;
    auto   previous = Clock::now();
    double lag      = 0.0;
    while (game.isRunning())
    {
        const auto now = Clock::now();
        lag += std::chrono::duration<double>(now - previous).count();
        previous = now;

        game.processInput();
        while (lag >= kStepSeconds)
        {
            game.update(kStepSeconds);
            lag -= kStepSeconds;
        }
        game.render(lag / kStepSeconds);  // the fraction of a step to interpolate
    }
}
```

**Limits.** On a slow machine the fixed steps pile up: their number per
frame needs a cap. Some platforms own the loop and call the game instead.

[Chapter](https://gameprogrammingpatterns.com/game-loop.html)

### Update Method

**Problem.** Many independent objects must each act a little every frame.

**Solution.** Each object has an `update()`, and the game loop calls it on
every active object, once per frame. In the engine, `IContent::update()` is
this pattern.

```cpp
class IEntity
{
public:
    virtual ~IEntity()                      = default;
    virtual void update(float deltaSeconds) = 0;
};

void updateAll(std::span<const std::unique_ptr<IEntity>> entities, float deltaSeconds)
{
    for (const auto &entity : entities)
    {
        entity->update(deltaSeconds);
    }
}
```

**Limits.** The order matters: an object sees the others already updated in
the same frame. Adding or removing objects during the loop needs care. With
many objects, a virtual call and a scattered object each are costly: see
[Component](#component) and [Data Locality](#data-locality).

[Chapter](https://gameprogrammingpatterns.com/update-method.html)

## Behavioural patterns

### Bytecode

**Problem.** Behaviour must be written by designers or modders, changed
without rebuilding the engine, and kept from harming it.

**Solution.** A small instruction set run by a virtual machine, usually with
a stack; the behaviour is data, compiled into those instructions. The engine
scripts its games in Lua, which is such a virtual machine: the pattern is
used through Lua rather than written again.

```cpp
enum class EOp : std::uint8_t { Push, Add, Print };

void execute(std::span<const std::uint8_t> code)
{
    std::vector<int> stack;
    for (std::size_t pc = 0; pc < code.size(); ++pc)
    {
        switch (static_cast<EOp>(code[pc]))
        {
            case EOp::Push:
                stack.push_back(code[++pc]);
                break;
            case EOp::Add: {
                const int right = stack.back();
                stack.pop_back();
                stack.back() += right;
                break;
            }
            case EOp::Print:
                std::println("{}", stack.back());
                break;
        }
    }
}
```

**Limits.** A virtual machine, its compiler and its debugging tools are a
large amount of work; an existing one is the better choice.

[Chapter](https://gameprogrammingpatterns.com/bytecode.html)

### Subclass Sandbox

**Problem.** Many subclasses, such as the superpowers of a game, each need
sounds, particles and physics, and every subclass ends up coupled to every
system.

**Solution.** The base class offers a set of protected operations, and each
subclass implements one protected virtual function using only those
operations.

```cpp
class ISuperpower
{
public:
    virtual ~ISuperpower() = default;

    void trigger()
    {
        activate();
    }

protected:
    virtual void activate() = 0;
    void         move(float x, float y, float z);
    void         playSound(std::string_view sound);
    void         spawnParticles(std::string_view effect, int count);
};

class SkyLaunch final : public ISuperpower
{
protected:
    void activate() override
    {
        playSound("sky_launch");
        spawnParticles("dust", 10);
        move(0.0F, 0.0F, 20.0F);
    }
};
```

**Limits.** The base class tends to grow into a class that does everything,
and every change to it reaches all the subclasses. It can delegate groups of
operations to helper objects.

[Chapter](https://gameprogrammingpatterns.com/subclass-sandbox.html)

### Type Object

**Problem.** Many kinds of things, such as the breeds of monster, differ by
their data; a class per kind needs a rebuild for each new kind, and
designers cannot add one.

**Solution.** One class describes a kind, loaded from data, and each
instance points to its kind.

```cpp
struct Breed
{
    std::string name;
    int         maxHealth = 0;
    std::string attack;
};

class Monster
{
public:
    explicit Monster(const Breed &breed) : m_breed(&breed), m_health(breed.maxHealth)
    {
    }

    std::string_view attack() const
    {
        return m_breed->attack;
    }

    int health() const
    {
        return m_health;
    }

private:
    const Breed *m_breed;
    int          m_health;
};
```

**Limits.** Data varies more easily than behaviour: a kind that behaves
differently needs [Bytecode](#bytecode) or callbacks. The kinds must outlive
their instances.

[Chapter](https://gameprogrammingpatterns.com/type-object.html)

## Decoupling patterns

### Component

**Problem.** One entity class that handles physics, rendering, sound and AI
grows huge, and inheritance cannot combine those behaviours freely.

**Solution.** Each domain becomes a component, and the entity is a container
of components. Components talk through the container, through messages, or
by direct reference.

```cpp
struct Transform
{
    float x = 0.0F;
    float y = 0.0F;
};

struct Velocity
{
    float dx = 0.0F;
    float dy = 0.0F;
};

struct Entity
{
    Transform               transform;
    std::optional<Velocity> velocity;  // only the entities that move have one
};

void move(Entity &entity, float deltaSeconds)
{
    if (entity.velocity)
    {
        entity.transform.x += entity.velocity->dx * deltaSeconds;
        entity.transform.y += entity.velocity->dy * deltaSeconds;
    }
}
```

**Limits.** Communication between components gets complex. Stored in arrays
by type and processed by systems, components become an entity component
system, which meets [Data Locality](#data-locality).

[Chapter](https://gameprogrammingpatterns.com/component.html)

### Event Queue

**Problem.** The sender of a notification must not wait for its receivers,
or run them at the wrong moment: a sound played from the gameplay code, or a
handler that sends an event back while handling one.

**Solution.** The events go into a queue, and the receiver processes it when
it chooses. A ring buffer avoids allocating.

```cpp
struct PlaySound
{
    std::string sound;
    float       volume = 1.0F;
};

void play(const PlaySound &request);

class AudioQueue
{
public:
    void push(PlaySound request)
    {
        m_pending.push_back(std::move(request));
    }

    void process()  // once per frame, on the audio side
    {
        for (const PlaySound &request : m_pending)
        {
            play(request);
        }
        m_pending.clear();
    }

private:
    std::vector<PlaySound> m_pending;
};
```

**Limits.** The world may have changed when an event is processed: the
event carries what the receiver needs, not references. A queue shared
between threads needs synchronisation, and events that send events can loop.

[Chapter](https://gameprogrammingpatterns.com/event-queue.html)

### Service Locator

**Problem.** A service, such as audio, is used from many places: passing it
everywhere is noisy, and a [Singleton](#singleton) fixes its implementation
and hides it.

**Solution.** A locator gives access to the service through its interface;
the implementation is provided at startup, and a null service stands in
until then.

```cpp
class IAudio
{
public:
    virtual ~IAudio()                         = default;
    virtual void play(std::string_view sound) = 0;
};

class NullAudio final : public IAudio
{
public:
    void play(std::string_view /*sound*/) override
    {
    }
};

class Locator
{
public:
    static IAudio &audio()
    {
        return *s_audio;
    }

    static void provide(IAudio *audio)
    {
        s_audio = audio != nullptr ? audio : &s_nullAudio;
    }

private:
    static inline NullAudio s_nullAudio;
    static inline IAudio   *s_audio = &s_nullAudio;
};
```

**Limits.** Access is still global, and the dependency stays hidden: passing
the service is better wherever it is practical. Keep the locator for services
used across the whole program.

[Chapter](https://gameprogrammingpatterns.com/service-locator.html)

## Optimisation patterns

### Data Locality

**Problem.** The processor waits on memory: objects scattered on the heap,
reached through pointers, miss the cache on every frame.

**Solution.** The data processed together is stored together, in the order
it is processed: arrays of values rather than arrays of pointers, and the
data used every frame apart from the data used rarely.

```cpp
// Rather than std::vector<std::unique_ptr<Particle>>, one array per field:
struct Particles
{
    std::vector<float> x;
    std::vector<float> y;
    std::vector<float> velocityX;
    std::vector<float> velocityY;
};

void update(Particles &particles, float deltaSeconds)
{
    for (std::size_t i = 0; i < particles.x.size(); ++i)
    {
        particles.x[i] += particles.velocityX[i] * deltaSeconds;
        particles.y[i] += particles.velocityY[i] * deltaSeconds;
    }
}
```

**Limits.** Measure the cache misses first. The layout works against
abstraction (no virtual call, indices rather than pointers), so it is worth
it only on code that runs a lot.

[Chapter](https://gameprogrammingpatterns.com/data-locality.html)

### Dirty Flag

**Problem.** Derived data is costly to compute, and its inputs change more
often than it is read.

**Solution.** A flag marks the derived data as out of date when an input
changes, and the data is computed again only when it is read while the flag
is set.

```cpp
struct Point
{
    float x = 0.0F;
    float y = 0.0F;
};

float computeLength(std::span<const Point> points);

class Path
{
public:
    void addPoint(Point point)
    {
        m_points.push_back(point);
        m_bDirty = true;
    }

    float length()
    {
        if (m_bDirty)
        {
            m_length = computeLength(m_points);
            m_bDirty = false;
        }
        return m_length;
    }

private:
    std::vector<Point> m_points;
    float              m_length = 0.0F;
    bool               m_bDirty = false;
};
```

**Limits.** Every change of an input must set the flag, or the data goes
stale. The computation happens at the first read, which may fall at a bad
moment. In a hierarchy, such as the transforms of a scene, a change of a
parent marks its children too.

[Chapter](https://gameprogrammingpatterns.com/dirty-flag.html)

### Object Pool

**Problem.** Objects created and destroyed all the time, such as particles
or bullets, fragment the heap and cost allocations in the middle of a frame.

**Solution.** A fixed array of objects allocated once; an inactive object is
reused instead of a new one being allocated. A free list finds an inactive
object without a search.

```cpp
struct Particle
{
    float x          = 0.0F;
    float y          = 0.0F;
    int   framesLeft = 0;  // 0: the particle is free
};

class ParticlePool
{
public:
    void create(float x, float y, int lifetime)
    {
        for (Particle &particle : m_particles)
        {
            if (particle.framesLeft == 0)
            {
                particle = {.x = x, .y = y, .framesLeft = lifetime};
                return;
            }
        }
        // The pool is full: the particle is dropped.
    }

private:
    static constexpr std::size_t kSize = 256;
    std::array<Particle, kSize>  m_particles{};
};
```

**Limits.** The size of the pool is a decision, and so is what happens when
it is full: drop the request, replace the oldest object, or grow. The memory
stays reserved when unused, and a reused object must be reset entirely.

[Chapter](https://gameprogrammingpatterns.com/object-pool.html)

### Spatial Partition

**Problem.** Finding the objects near a point, for collisions or neighbours,
by testing every pair grows with the square of their number.

**Solution.** The objects are indexed by position in a structure, such as a
grid, a quadtree or a bounding volume hierarchy, and a query only visits the
cells near the point.

```cpp
class Grid
{
public:
    void add(int unitId, float x, float y)
    {
        m_cells[key(x, y)].push_back(unitId);
    }

    // The units in the cell of (x, y); a full query also visits the 8 cells around it.
    std::span<const int> cellAt(float x, float y) const
    {
        const auto cell = m_cells.find(key(x, y));
        return cell != m_cells.end() ? std::span<const int>(cell->second) : std::span<const int>();
    }

private:
    static constexpr float kCellSize = 16.0F;

    static std::int64_t key(float x, float y)
    {
        const auto cellX = static_cast<std::int64_t>(std::floor(x / kCellSize));
        const auto cellY = static_cast<std::int64_t>(std::floor(y / kCellSize));
        return (cellX * (std::int64_t{1} << 32)) + (cellY & 0xFFFFFFFF);
    }

    std::unordered_map<std::int64_t, std::vector<int>> m_cells;
};
```

**Limits.** A moving object must be indexed again. The structure depends on
how the objects spread: a grid for an even density, a tree for clusters. It
only pays with many objects.

[Chapter](https://gameprogrammingpatterns.com/spatial-partition.html)

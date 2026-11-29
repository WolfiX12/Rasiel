# Rasiel

I made this as a test project to get better at C++. It isn't meant for public use.

The idea was to bring the Explorer from Roblox Studio over to C++, in a substantially simple form , so its easier for me to work with the objects I create and their data . The independent code is in `Rasiel/Rasiel.h`

## How Instance works

Everything is an `Instance`. It has a `name`, a `className`, a `parent` and its `children`, so together they form a tree that starts at `app .root`. 

You create objects with `Explorer:createObject(className , parent , name)`. If a behavior is registered for that class in `ClassRegistry`, it gets attached mechanically (`Classes/Player.h` is an example). You can get it back with `getComponent<T>()`, and `notify()` tells it that something changed.

```cpp
ClassRegistry::Register("Player", [] { return std::make_shared<Classes::Player>(); });

App app;
auto hero = Explorer::createObject("Player", app.root, "Hero");
hero->getComponent<Classes::Player>()->damage(25);
```

## Compared to Roblox

| Roblox | Rasiel |
|---|---|
| `Instance.new("Player")` | `Explorer::createObject("Player", parent, "Hero")` |
| `workspace.Hero` | `Explorer::FindByPath(app, "Hero")` |
| `.Changed` fires by itself | you call `notify()` yourself |
| siblings can share a name | names must be unique |
| `Destroy()`, changing `Parent` | not implemented |

## Known issues

I know about these and havent fixed them.

- Creating a child with an existing name silently replaces the old one
- You cant remove, rename or move a single object (changing `name` doesnt update the path lookup)
- Children have no fixed order
- The size shown by `debug()` is only a rough estimate
- `CMakeLists.txt` still has the old project name and extra libraries (IM TO LAZY TO DELETE IT)

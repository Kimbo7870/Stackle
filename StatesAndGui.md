Hi,

the application is built on a state machine.
If you implement a state, first look at its header definition and take the `mainMenuState.cpp` as an example.

We are using raylib for any GUI related operations. Please refer to https://www.raylib.com
Please use components from ui/components. If you have issues with any of the components, please reach out to me and i'll try to fix it! If we are missing components, either create one yourself or let me know.


### Program Flow
Make yourself familiar with the program flow! The current program flow is this:

1. `main()` creates an instance of `App` and calls `App::run()`
2. `App::run()` initializes the window using raylib and pushes the initial state (for now it's `mainMenuState`) onto the `StateMachine`
3. The `App` enters its main loop. In each frame, it calls `handleInput()`, `update()` and `render()` on the StateMachine.
4. The `StateMachine` then delegates these calls to whatever state is currently on top of the stack

### IState
For whatever state you implement, you can take a look at `mainMenuState.cpp` to get an idea of how it should be done. 
As you can see, most of the function calls are raylib functions!

### How to change scenes
Your state class has a `StateMachine& stateMachine` member. Use it to transition between states.

- To switch from your state to a newone (e.g. a pause menu)
  ```cpp
  stateMachine.pushState(std::make_unique<pauseState>(stateMachine));
  ````

### How to Test Your State
To see your state when the game launches, you only need to change **one line** in `app.cpp``

1. Include your new state's header at the top of `app.cpp``
2. In `App::run()`, change the `pushState` call to create an instance of your state
```cpp
void App::run() {
    // ...
    // Change this line to create an instance of your state
    states.pushState(std::make_unique<GameState>(states)); 
    // ...
}
```

**If you have any questions or proposals, please feel free to reach out to Jan or Jeffrey!**
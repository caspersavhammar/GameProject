#pragma once

class State
{
public:
    State();
    virtual ~State();

    int tick(float delta);
    void draw() const;

private:
    virtual void begin() = 0;
    virtual void end() = 0;
};

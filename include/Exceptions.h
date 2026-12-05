#ifndef EXCEPTIONS_H
#define EXCEPTIONS_H

#include <exception>
#include <string>


class GameException : public std::exception {
protected:
    std::string message;                // protected: derived exceptions can read/extend it

public:
    explicit GameException(const std::string& message) : message(message) {}
    virtual ~GameException() noexcept {}
    const char* what() const noexcept override { return message.c_str(); }
};

// Team<T>::get() / Player::getDragon() with a bad index.
class IndexException : public GameException {
public:
    IndexException(int index, int size)
        : GameException("Index " + std::to_string(index) + " is out of range (size "
                        + std::to_string(size) + ")") {}
};

// Adding to a full Team<T> / stable.
class TeamFullException : public GameException {
public:
    explicit TeamFullException(int limit)
        : GameException("Team is full (limit " + std::to_string(limit) + ")") {}
};

// Using a move that is not allowed right now (cooldown, no heals left, ...).
class InvalidMoveException : public GameException {
public:
    explicit InvalidMoveException(const std::string& reason) : GameException(reason) {}
};

// Acting with, or switching to, a fainted dragon.
class DeadDragonException : public GameException {
public:
    explicit DeadDragonException(const std::string& dragonName)
        : GameException(dragonName + " has fainted and cannot do that!") {}
};

// Breeding with invalid parents.
class BreedingException : public GameException {
public:
    explicit BreedingException(const std::string& reason) : GameException(reason) {}
};

#endif

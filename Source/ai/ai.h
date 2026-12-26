#pragma once

#include "mm/mm.h"

MM_NAMESPACE(ai)

MM_NAMESPACE_END()

// FWDECL_START
MM_NAMESPACE(ai)
enum BehaviorNodeEventFlag : uint8;
enum BehaviorNodeEventType : uint8;
struct BehaviorNodeEvent;
struct BehaviorNodeInfo;
class BehaviorNode;
class BehaviorTree;
class Blackboard;
class CompositeNode;
class DecoratorNode;
class ParallelNode;
class RootNode;
class SelectorNode;
class SequenceNode;
class TaskNode;
template <typename TStateType> class Fsm;
template <typename TStateType> class Hfsm;
MM_NAMESPACE_END()
// FWDECL_END

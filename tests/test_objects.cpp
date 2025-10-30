#include <gtest/gtest.h>
#include "Object.hpp"
#include <future>
#include <thread>

// Test derived classes
class TestComponent : public Object {};
class TestBehaviour : public Object {};
class TestMesh : public Object {};

class ObjectTest : public ::testing::Test {
protected:
    void SetUp() override {
        // Reset static state between tests
        Object::reset();
    }

    void TearDown() override {
        Object::reset();
    }
};

TEST_F(ObjectTest, InstanceIDManagement) {
    auto obj1 = std::make_shared<Object>();
    auto obj2 = std::make_shared<Object>();
    
    EXPECT_GT(obj2->get_instance_id(), obj1->get_instance_id());
    EXPECT_NE(obj1->get_instance_id(), obj2->get_instance_id());
}


// TEST_F(ObjectTest, NameProperty) {
//     auto obj = std::make_shared<Object>();
//     obj->name = "TestObject";
    
//     EXPECT_EQ(obj->name, "TestObject");
//     EXPECT_EQ(obj->to_string(), "TestObject");
// }

// TEST_F(ObjectTest, BasicDestruction) {
//     auto obj = 
//     int instanceID = obj->get_instance_id();
    
//     Object::destroy(obj);
//     // EngineCore::update(0.1f); // Simulate engine update
    
//     // EXPECT_TRUE(obj->m_destroy_pending);
//     EXPECT_FALSE(Object::find_any_object_by_type<Object>());
//     delete Object
// }

// TEST_F(ObjectTest, ImmediateDestruction) {
//     auto obj = std::make_shared<Object>();
//     Object::destroy_immediate(obj);
    
//     EXPECT_EQ(Object::find_any_object_by_type<Object>(), nullptr);
// }

// TEST_F(ObjectTest, FindObjectsByType) {
//     auto obj1 = std::make_shared<TestComponent>();
//     auto obj2 = std::make_shared<TestBehaviour>();
//     auto obj3 = std::make_shared<TestComponent>();

//     auto components = Object::find_objects_by_type<TestComponent>();
//     EXPECT_EQ(components.size(), 2);
    
//     auto behaviours = Object::find_objects_by_type<TestBehaviour>();
//     EXPECT_EQ(behaviours.size(), 1);
// }

// TEST_F(ObjectTest, FindInactiveObjects) {
//     auto obj = std::make_shared<TestComponent>();
//     obj->hide_flags = Object::HideFlags::HideInHierarchy;
    
//     auto foundActive = Object::find_objects_by_type<TestComponent>();
//     EXPECT_EQ(foundActive.size(), 0);
    
//     auto foundInactive = Object::find_objects_by_type<TestComponent>(
//         Object::FindObjectsInactive::Include);
//     EXPECT_EQ(foundInactive.size(), 1);
// }

// TEST_F(ObjectTest, InstantiationBasic) {
//     auto original = std::make_shared<TestComponent>();
//     original->name = "Original";
    
//     auto clone = Object::instantiate(original);
    
//     EXPECT_NE(original->get_instance_id(), clone->get_instance_id());
//     EXPECT_EQ(clone->name, "Original");
//     EXPECT_NE(original, clone);
// }

// TEST_F(ObjectTest, ParentedInstantiation) {
//     auto parent = std::make_shared<TransformComponent>();
//     auto original = std::make_shared<TestComponent>();
    
//     auto clone = Object::instantiate(original, *parent);
    
//     EXPECT_EQ(clone->transform.parent.lock(), parent);
//     EXPECT_FLOAT_EQ(clone->transform.position.x, 0.0f);
// }

// TEST_F(ObjectTest, AsyncInstantiation) {
//     auto futureObj = Object::instantiate_async<TestMesh>();
    
//     // Wait for async operation
//     auto obj = futureObj.get();
    
//     EXPECT_NE(obj, nullptr);
//     EXPECT_TRUE(Object::find_any_object_by_type<TestMesh>());
// }

// TEST_F(ObjectTest, DontDestroyOnLoad) {
//     auto persistentObj = std::make_shared<Object>();
//     Object::dont_destroy_on_load(persistentObj);
    
//     // Simulate scene load
//     Object::Reset(true); // Keep persistent objects
    
//     EXPECT_TRUE(Object::find_any_object_by_type<Object>());
// }

// TEST_F(ObjectTest, StressTest) {
//     const int NUM_OBJECTS = 1000;
//     std::vector<std::shared_ptr<Object>> objects;
    
//     for(int i = 0; i < NUM_OBJECTS; ++i) {
//         objects.push_back(std::make_shared<Object>());
//     }
    
//     EXPECT_EQ(Object::find_objects_by_type<Object>().size(), NUM_OBJECTS);
    
//     // Destroy half
//     for(int i = 0; i < NUM_OBJECTS/2; ++i) {
//         Object::destroy(objects[i]);
//     }
    
//     EngineCore::update(0.0f);
//     EXPECT_EQ(Object::find_objects_by_type<Object>().size(), NUM_OBJECTS/2);
// }

// TEST_F(ObjectTest, ThreadSafety) {
//     const int NUM_THREADS = 4;
//     std::vector<std::thread> threads;
//     std::atomic<int> created(0);
    
//     for(int i = 0; i < NUM_THREADS; ++i) {
//         threads.emplace_back([&] {
//             for(int j = 0; j < 100; ++j) {
//                 auto obj = std::make_shared<Object>();
//                 ++created;
//             }
//         });
//     }
    
//     for(auto& t : threads) t.join();
    
//     EXPECT_EQ(created.load(), NUM_THREADS * 100);
//     EXPECT_EQ(Object::find_objects_by_type<Object>().size(), NUM_THREADS * 100);
// }

// TEST_F(ObjectTest, MemoryLeakCheck) {
//     auto original = std::make_shared<TestComponent>();
//     for(int i = 0; i < 10; ++i) {
//         auto clone = Object::instantiate(original);
//     }
    
//     Object::destroy_immediate(original);
//     EngineCore::update(0.0f);
    
//     EXPECT_EQ(Object::find_objects_by_type<TestComponent>().size(), 10);
//     // All clones should still exist
// }

// TEST_F(ObjectTest, InvalidOperations) {
//     // Test null destruction
//     Object::destroy(nullptr);
//     Object::destroy_immediate(nullptr);
    
//     // Test double destruction
//     auto obj = std::make_shared<Object>();
//     Object::destroy(obj);
//     Object::destroy(obj); // Should handle gracefully
    
//     SUCCEED(); // No crash
// }

// TEST_F(ObjectTest, HideFlagsFunctionality) {
//     auto hiddenObj = std::make_shared<Object>();
//     hiddenObj->hide_flags = Object::HideFlags::HideInHierarchy;
    
//     auto visibleObj = std::make_shared<Object>();
    
//     auto foundObjects = Object::find_objects_by_type<Object>();
//     EXPECT_EQ(foundObjects.size(), 1);
    
//     auto allObjects = Object::find_objects_by_type<Object>(
//         Object::FindObjectsInactive::Include);
//     EXPECT_EQ(allObjects.size(), 2);
// }
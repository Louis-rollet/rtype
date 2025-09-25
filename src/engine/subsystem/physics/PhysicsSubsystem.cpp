#include "bboc/engine/subsystem/physics/PhysicsSubsystem.hpp"

#include "bboc/engine/subsystem/physics/event/CollisionEvent.hpp"

#include "bboc/engine/subsystem/physics/component/CollisionBoxComponent.hpp"

namespace BBOC {
    PhysicsSubsystem::PhysicsSubsystem() : Subsystem("physics") {}

    namespace {
        Vector2d rotatePoint(Vector2d& point, double angle) {
            double cosTheta = std::cos(angle);
            double sinTheta = std::sin(angle);

            return Vector2d(
                point.x() * cosTheta - point.y() * sinTheta,
                point.x() * sinTheta + point.y() * cosTheta
            );
        }
        
        std::vector<Vector2d> getRotatedCorners(Rectangle2d& rect, double rotation, Vector2d& position) {
            std::vector<Vector2d> corners = {
                Vector2d(0., 0.),
                Vector2d(rect.width(), 0.),
                Vector2d(rect.width(), rect.height()),
                Vector2d(0., rect.height())
            };
            
            std::vector<Vector2d> rotatedCorners;
            for (auto& corner : corners) {
                Vector2d rotatedCorner = rotatePoint(corner, rotation);
                rotatedCorners.push_back(rotatedCorner + position);
            }
            
            return rotatedCorners;
        }
        
        void projectPoints(std::vector<Vector2d>& points, Vector2d& axis, 
                        double& minProj, double& maxProj) {
            minProj = std::numeric_limits<double>::max();
            maxProj = std::numeric_limits<double>::lowest();
            
            for (auto& point : points) {
                double proj = point.x() * axis.x() + point.y() * axis.y();
                minProj = std::min(minProj, proj);
                maxProj = std::max(maxProj, proj);
            }
        }
        
        Vector2d getPerpendicular(Vector2d& v) {
            return Vector2d(-v.y(), v.x());
        }
        
        bool rangesOverlap(double min1, double max1, double min2, double max2) {
            return min1 <= max2 && min2 <= max1;
        }
    }

    bool PhysicsSubsystem::checkCollision(Rectangle2d &rect1, Vector2d &pos1, double rot1, Vector2d &offset1, double scale1,
                                               Rectangle2d &rect2, Vector2d &pos2, double rot2, Vector2d &offset2, double scale2) {
        Vector2d adjustedPos1 = pos1 + offset1;
        Vector2d adjustedPos2 = pos2 + offset2;

        rect1.width() = rect1.width() * scale1;
        rect1.height() = rect1.height() * scale1;
        rect2.width() = rect2.width() * scale2;
        rect2.height() = rect2.height() * scale2;

        std::vector<Vector2d> corners1 = getRotatedCorners(rect1, rot1, adjustedPos1);
        std::vector<Vector2d> corners2 = getRotatedCorners(rect2, rot2, adjustedPos2);
        
        Vector2d new1 = corners1[1] - corners1[0];
        Vector2d new2 = corners1[2] - corners1[1];
        Vector2d new3 = corners2[1] - corners2[0];
        Vector2d new4 = corners2[2] - corners2[1];
        
        std::vector<Vector2d> axes = {
            getPerpendicular(new1),
            getPerpendicular(new2),
            getPerpendicular(new3),
            getPerpendicular(new4)
        };
        
        for (auto& axis : axes) {
            double minProj1, maxProj1, minProj2, maxProj2;
            
            projectPoints(corners1, axis, minProj1, maxProj1);
            projectPoints(corners2, axis, minProj2, maxProj2);
            
            if (!rangesOverlap(minProj1, maxProj1, minProj2, maxProj2)) {
                return false;
            }
        }
        
        return true;
    }

    void PhysicsSubsystem::postUpdate(double) {
        #if defined(BBOC_SERVER)
        auto world = BBOC::engine->getGame()->getActiveWorld().lock();
        if (!world) return;

        std::unordered_map<UID, std::shared_ptr<Actor>> actors = world->getActors();
        std::set<std::pair<UID, UID>> collidedPairs;

        for (auto &[uid1, actor1] : actors) {
            std::vector<std::shared_ptr<CollisionBoxComponent>> collisionBox1 = actor1->getComponents<CollisionBoxComponent>();
            for (auto col1 : collisionBox1) {
                if (!col1) continue;

                Rectangle2d rect1 = col1->getRectangle();
                double rot1 = actor1->getRotation();
                Vector2d pos1 = actor1->getCameraPosition(world->getCamera());
                Vector2d offset1 = col1->getOffset();
                double scale1 = actor1->getScale().x();

                for (auto &[uid2, actor2] : actors) {
                    if (uid1 == uid2) continue;
                    std::vector<std::shared_ptr<CollisionBoxComponent>> collisionBox2 = actor2->getComponents<CollisionBoxComponent>();
                    
                    for (auto col2 : collisionBox2) {
                        if (!col2) continue;

                        Rectangle2d rect2 = col2->getRectangle();
                        double rot2 = actor2->getRotation();
                        Vector2d pos2 = actor2->getCameraPosition(world->getCamera());
                        Vector2d offset2 = col2->getOffset();
                        double scale2 = actor2->getScale().x();

                        auto pair = std::minmax(uid1, uid2);
                        if (collidedPairs.find(pair) != collidedPairs.end()) continue;
                        bool intersects = this->checkCollision(
                            rect1, pos1, rot1, offset1, scale1,
                            rect2, pos2, rot2, offset2, scale2);

                        if (intersects) {
                            collidedPairs.insert(pair);
                            BBOC::engine->getSubsystem<PhysicsSubsystem>()->getEventBus()
                                .emit<CollisionEvent>(actor1, actor2, col1, col2);
                            BBOC::engine->getSubsystem<PhysicsSubsystem>()->getEventBus()
                                .emit<CollisionEvent>(actor2, actor1, col2, col1);
                        }
                    }
                }
            }
        }
        #endif
    }
}

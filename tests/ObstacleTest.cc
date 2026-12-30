/*
 * ObstacleTest.cc
 * RVO2 Library
 *
 * SPDX-FileCopyrightText: 2008 University of North Carolina at Chapel Hill
 * SPDX-License-Identifier: Apache-2.0
 *
 * Licensed under the Apache License, Version 2.0 (the "License");
 * you may not use this file except in compliance with the License.
 * You may obtain a copy of the License at
 *
 *     https://www.apache.org/licenses/LICENSE-2.0
 *
 * Unless required by applicable law or agreed to in writing, software
 * distributed under the License is distributed on an "AS IS" BASIS,
 * WITHOUT WARRANTIES OR CONDITIONS OF ANY KIND, either express or implied.
 * See the License for the specific language governing permissions and
 * limitations under the License.
 *
 * Please send all bug reports to <geom@cs.unc.edu>.
 *
 * The authors may be contacted via:
 *
 * Jur van den Berg, Stephen J. Guy, Jamie Snape, Ming C. Lin, Dinesh Manocha
 * Dept. of Computer Science
 * 201 S. Columbia St.
 * Frederick P. Brooks, Jr. Computer Science Bldg.
 * Chapel Hill, N.C. 27599-3175
 * United States of America
 *
 * <https://gamma.cs.unc.edu/RVO2/>
 */

#include <gtest/gtest.h>

#include <algorithm>
#include <cmath>
#include <vector>

#include "RVO.h"

namespace {
float distanceToBox(const RVO::Vector2 &p, float minX, float maxX, float minY,
                    float maxY) {
  const float dx = std::max(std::max(minX - p.x(), 0.0F), p.x() - maxX);
  const float dy = std::max(std::max(minY - p.y(), 0.0F), p.y() - maxY);
  return std::sqrt(dx * dx + dy * dy);
}
}  // namespace

TEST(ObstacleTest, InvalidObstacleReturnsError) {
  RVO::RVOSimulator simulator;
  std::vector<RVO::Vector2> singleVertex;
  singleVertex.push_back(RVO::Vector2(0.0F, 0.0F));
  EXPECT_EQ(simulator.addObstacle(singleVertex), RVO::RVO_ERROR);
}

TEST(ObstacleTest, VisibilityAndAvoidance) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);

  std::vector<RVO::Vector2> box;
  box.push_back(RVO::Vector2(-2.0F, -2.0F));
  box.push_back(RVO::Vector2(2.0F, -2.0F));
  box.push_back(RVO::Vector2(2.0F, 2.0F));
  box.push_back(RVO::Vector2(-2.0F, 2.0F));
  EXPECT_NE(simulator.addObstacle(box), RVO::RVO_ERROR);
  simulator.processObstacles();

  EXPECT_FALSE(simulator.queryVisibility(RVO::Vector2(-10.0F, 0.0F),
                                         RVO::Vector2(10.0F, 0.0F), 0.5F));
  EXPECT_TRUE(simulator.queryVisibility(RVO::Vector2(-10.0F, 5.0F),
                                        RVO::Vector2(10.0F, 5.0F), 0.5F));

  const std::size_t agent = simulator.addAgent(RVO::Vector2(-8.0F, 0.2F));
  const RVO::Vector2 goal(8.0F, 0.2F);

  for (int step = 0; step < 200; ++step) {
    RVO::Vector2 goalVector = goal - simulator.getAgentPosition(agent);
    if (RVO::absSq(goalVector) > 2.25F) {
      goalVector = RVO::normalize(goalVector) * 1.5F;
    }
    simulator.setAgentPrefVelocity(agent, goalVector);
    simulator.doStep();

    const RVO::Vector2 &p = simulator.getAgentPosition(agent);
    ASSERT_TRUE(std::isfinite(p.x()) && std::isfinite(p.y()));
    EXPECT_GE(distanceToBox(p, -2.0F, 2.0F, -2.0F, 2.0F), 1.0F - 1e-2F);
  }
}

TEST(ObstacleTest, QueryVisibilityBeforeProcessReturnsTrue) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> segment;
  segment.push_back(RVO::Vector2(0.0F, -2.0F));
  segment.push_back(RVO::Vector2(0.0F, 2.0F));
  EXPECT_NE(simulator.addObstacle(segment), RVO::RVO_ERROR);
  EXPECT_TRUE(simulator.queryVisibility(RVO::Vector2(-5.0F, 0.0F),
                                        RVO::Vector2(5.0F, 0.0F), 0.5F));
}

TEST(ObstacleTest, TwoVertexSegmentObstacle) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> segment;
  segment.push_back(RVO::Vector2(0.0F, -2.0F));
  segment.push_back(RVO::Vector2(0.0F, 2.0F));
  EXPECT_NE(simulator.addObstacle(segment), RVO::RVO_ERROR);
  simulator.processObstacles();

  EXPECT_FALSE(simulator.queryVisibility(RVO::Vector2(-5.0F, 0.0F),
                                         RVO::Vector2(5.0F, 0.0F), 0.5F));

  const std::size_t agent = simulator.addAgent(RVO::Vector2(-3.0F, 0.1F));
  simulator.setAgentPrefVelocity(agent, RVO::Vector2(1.5F, 0.0F));
  for (int step = 0; step < 20; ++step) {
    simulator.doStep();
    const RVO::Vector2 &pos = simulator.getAgentPosition(agent);
    ASSERT_TRUE(std::isfinite(pos.x()) && std::isfinite(pos.y()));
  }
}

TEST(ObstacleTest, ConcaveObstacleAndCloseAgent) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> lShape;
  lShape.push_back(RVO::Vector2(-3.0F, -3.0F));
  lShape.push_back(RVO::Vector2(3.0F, -3.0F));
  lShape.push_back(RVO::Vector2(3.0F, 0.0F));
  lShape.push_back(RVO::Vector2(0.0F, 0.0F));
  lShape.push_back(RVO::Vector2(0.0F, 3.0F));
  lShape.push_back(RVO::Vector2(-3.0F, 3.0F));
  EXPECT_NE(simulator.addObstacle(lShape), RVO::RVO_ERROR);
  simulator.processObstacles();

  const std::size_t agent = simulator.addAgent(RVO::Vector2(0.5F, 0.5F));
  simulator.setAgentPrefVelocity(agent, RVO::Vector2(-1.0F, -1.0F));
  for (int step = 0; step < 20; ++step) {
    simulator.doStep();
    const RVO::Vector2 &pos = simulator.getAgentPosition(agent);
    ASSERT_TRUE(std::isfinite(pos.x()) && std::isfinite(pos.y()));
  }
}

TEST(ObstacleTest, NarrowDoorwayTwoAgents) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> topWall;
  topWall.push_back(RVO::Vector2(-1.0F, 2.5F));
  topWall.push_back(RVO::Vector2(1.0F, 2.5F));
  topWall.push_back(RVO::Vector2(1.0F, 10.0F));
  topWall.push_back(RVO::Vector2(-1.0F, 10.0F));
  std::vector<RVO::Vector2> bottomWall;
  bottomWall.push_back(RVO::Vector2(-1.0F, -10.0F));
  bottomWall.push_back(RVO::Vector2(1.0F, -10.0F));
  bottomWall.push_back(RVO::Vector2(1.0F, -2.5F));
  bottomWall.push_back(RVO::Vector2(-1.0F, -2.5F));
  EXPECT_NE(simulator.addObstacle(topWall), RVO::RVO_ERROR);
  EXPECT_NE(simulator.addObstacle(bottomWall), RVO::RVO_ERROR);
  simulator.processObstacles();

  const std::size_t agent0 = simulator.addAgent(RVO::Vector2(-6.0F, 0.2F));
  const std::size_t agent1 = simulator.addAgent(RVO::Vector2(6.0F, -0.2F));
  const RVO::Vector2 goal0(6.0F, 0.2F);
  const RVO::Vector2 goal1(-6.0F, -0.2F);

  for (int step = 0; step < 200; ++step) {
    RVO::Vector2 g0 = goal0 - simulator.getAgentPosition(agent0);
    if (RVO::absSq(g0) > 2.25F) {
      g0 = RVO::normalize(g0) * 1.5F;
    }
    RVO::Vector2 g1 = goal1 - simulator.getAgentPosition(agent1);
    if (RVO::absSq(g1) > 2.25F) {
      g1 = RVO::normalize(g1) * 1.5F;
    }
    simulator.setAgentPrefVelocity(agent0, g0);
    simulator.setAgentPrefVelocity(agent1, g1);
    simulator.doStep();

    const RVO::Vector2 &p0 = simulator.getAgentPosition(agent0);
    const RVO::Vector2 &p1 = simulator.getAgentPosition(agent1);
    ASSERT_TRUE(std::isfinite(p0.x()) && std::isfinite(p0.y()));
    ASSERT_TRUE(std::isfinite(p1.x()) && std::isfinite(p1.y()));
    EXPECT_GE(RVO::abs(p0 - p1), 2.0F - 1e-2F);
    EXPECT_GE(distanceToBox(p0, -1.0F, 1.0F, 2.5F, 10.0F), 1.0F - 1e-2F);
    EXPECT_GE(distanceToBox(p0, -1.0F, 1.0F, -10.0F, -2.5F), 1.0F - 1e-2F);
    EXPECT_GE(distanceToBox(p1, -1.0F, 1.0F, 2.5F, 10.0F), 1.0F - 1e-2F);
    EXPECT_GE(distanceToBox(p1, -1.0F, 1.0F, -10.0F, -2.5F), 1.0F - 1e-2F);
  }
}

TEST(ObstacleTest, OverlappingObstacleRecovery) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> segment;
  segment.push_back(RVO::Vector2(0.0F, -4.0F));
  segment.push_back(RVO::Vector2(0.0F, 4.0F));
  EXPECT_NE(simulator.addObstacle(segment), RVO::RVO_ERROR);
  simulator.processObstacles();

  const std::size_t agent = simulator.addAgent(RVO::Vector2(0.2F, 0.0F));
  simulator.setAgentPrefVelocity(agent, RVO::Vector2(1.5F, 0.0F));
  for (int step = 0; step < 20; ++step) {
    simulator.doStep();
    const RVO::Vector2 &pos = simulator.getAgentPosition(agent);
    const RVO::Vector2 &vel = simulator.getAgentVelocity(agent);
    ASSERT_TRUE(std::isfinite(pos.x()) && std::isfinite(pos.y()));
    ASSERT_TRUE(std::isfinite(vel.x()) && std::isfinite(vel.y()));
  }
  EXPECT_GT(
      distanceToBox(simulator.getAgentPosition(agent), 0.0F, 0.0F, -4.0F, 4.0F),
      0.2F);
}

/*
 * AvoidanceTest.cc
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

#include <cmath>
#include <vector>

#include "RVO.h"

namespace {
const float RVO_EPSILON = 1e-2F;
const float RVO_TWO_PI = 6.28318530717958647692F;

void setPreferredVelocities(RVO::RVOSimulator *simulator,
                            const std::vector<RVO::Vector2> &goals,
                            float maxSpeed) {
  for (std::size_t i = 0U; i < simulator->getNumAgents(); ++i) {
    RVO::Vector2 goalVector = goals[i] - simulator->getAgentPosition(i);
    const float distSq = RVO::absSq(goalVector);
    if (distSq > maxSpeed * maxSpeed) {
      goalVector = RVO::normalize(goalVector) * maxSpeed;
    }
    simulator->setAgentPrefVelocity(i, goalVector);
  }
}

void assertNoCollisions(const RVO::RVOSimulator &simulator) {
  for (std::size_t i = 0U; i < simulator.getNumAgents(); ++i) {
    const RVO::Vector2 &positionI = simulator.getAgentPosition(i);
    ASSERT_TRUE(std::isfinite(positionI.x()) && std::isfinite(positionI.y()));
    for (std::size_t j = i + 1U; j < simulator.getNumAgents(); ++j) {
      const float minDist =
          simulator.getAgentRadius(i) + simulator.getAgentRadius(j);
      EXPECT_GE(RVO::abs(positionI - simulator.getAgentPosition(j)),
                minDist - RVO_EPSILON);
    }
  }
}

bool reachedGoal(const RVO::RVOSimulator &simulator,
                 const std::vector<RVO::Vector2> &goals) {
  for (std::size_t i = 0U; i < simulator.getNumAgents(); ++i) {
    const float r = simulator.getAgentRadius(i);
    if (RVO::absSq(simulator.getAgentPosition(i) - goals[i]) > r * r) {
      return false;
    }
  }
  return true;
}
}  // namespace

TEST(AvoidanceTest, TwoAgentsHeadOnSwapExactSymmetryNoCollision) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> goals;
  simulator.addAgent(RVO::Vector2(-10.0F, 0.0F));
  goals.push_back(RVO::Vector2(10.0F, 0.0F));
  simulator.addAgent(RVO::Vector2(10.0F, 0.0F));
  goals.push_back(RVO::Vector2(-10.0F, 0.0F));

  for (int step = 0; step < 120; ++step) {
    setPreferredVelocities(&simulator, goals, 1.5F);
    simulator.doStep();
    assertNoCollisions(simulator);
  }
}

TEST(AvoidanceTest, TwoAgentsHeadOnSwapReachesTargets) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> goals;
  simulator.addAgent(RVO::Vector2(-10.0F, 0.05F));
  goals.push_back(RVO::Vector2(10.0F, 0.0F));
  simulator.addAgent(RVO::Vector2(10.0F, -0.05F));
  goals.push_back(RVO::Vector2(-10.0F, 0.0F));

  bool done = false;
  for (int step = 0; step < 200; ++step) {
    setPreferredVelocities(&simulator, goals, 1.5F);
    simulator.doStep();
    assertNoCollisions(simulator);
    if (reachedGoal(simulator, goals)) {
      done = true;
      break;
    }
  }
  EXPECT_TRUE(done);
}

TEST(AvoidanceTest, TwoAgentsCrossingPerpendicular) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> goals;
  simulator.addAgent(RVO::Vector2(-10.0F, 0.0F));
  goals.push_back(RVO::Vector2(10.0F, 0.0F));
  simulator.addAgent(RVO::Vector2(0.0F, -10.3F));
  goals.push_back(RVO::Vector2(0.0F, 10.0F));

  bool done = false;
  for (int step = 0; step < 200; ++step) {
    setPreferredVelocities(&simulator, goals, 1.5F);
    simulator.doStep();
    assertNoCollisions(simulator);
    if (reachedGoal(simulator, goals)) {
      done = true;
      break;
    }
  }
  EXPECT_TRUE(done);
}

TEST(AvoidanceTest, AgentAvoidsStationaryAgent) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> goals;
  simulator.addAgent(RVO::Vector2(-10.0F, 0.05F));
  goals.push_back(RVO::Vector2(10.0F, 0.0F));
  simulator.addAgent(RVO::Vector2(0.0F, 0.0F));
  simulator.setAgentMaxSpeed(1U, 0.0F);
  goals.push_back(RVO::Vector2(0.0F, 0.0F));

  bool done = false;
  for (int step = 0; step < 200; ++step) {
    setPreferredVelocities(&simulator, goals, 1.5F);
    simulator.setAgentPrefVelocity(1U, RVO::Vector2(0.0F, 0.0F));
    simulator.doStep();
    assertNoCollisions(simulator);
    EXPECT_FLOAT_EQ(simulator.getAgentPosition(1U).x(), 0.0F);
    EXPECT_FLOAT_EQ(simulator.getAgentPosition(1U).y(), 0.0F);
    if (reachedGoal(simulator, goals)) {
      done = true;
      break;
    }
  }
  EXPECT_TRUE(done);
}

TEST(AvoidanceTest, ThreeAgentsTriangleSwap) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> goals;
  for (std::size_t i = 0U; i < 3U; ++i) {
    const float angle = static_cast<float>(i) * (RVO_TWO_PI / 3.0F);
    const RVO::Vector2 pos(10.0F * std::cos(angle), 10.0F * std::sin(angle));
    const RVO::Vector2 offset(-0.3F * std::sin(angle), 0.3F * std::cos(angle));
    simulator.addAgent(pos + offset);
    goals.push_back(-pos);
  }

  bool done = false;
  for (int step = 0; step < 300; ++step) {
    setPreferredVelocities(&simulator, goals, 1.5F);
    simulator.doStep();
    assertNoCollisions(simulator);
    if (reachedGoal(simulator, goals)) {
      done = true;
      break;
    }
  }
  EXPECT_TRUE(done);
}

TEST(AvoidanceTest, FourAgentsSymmetricCross) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> goals;
  const RVO::Vector2 starts[4] = {
      RVO::Vector2(10.0F, 0.4F),
      RVO::Vector2(-10.0F, -0.4F),
      RVO::Vector2(-0.4F, 10.0F),
      RVO::Vector2(0.4F, -10.0F),
  };
  const RVO::Vector2 goalPositions[4] = {
      RVO::Vector2(-10.0F, 0.0F),
      RVO::Vector2(10.0F, 0.0F),
      RVO::Vector2(0.0F, -10.0F),
      RVO::Vector2(0.0F, 10.0F),
  };
  for (int i = 0; i < 4; ++i) {
    simulator.addAgent(starts[i]);
    goals.push_back(goalPositions[i]);
  }

  bool done = false;
  for (int step = 0; step < 360; ++step) {
    setPreferredVelocities(&simulator, goals, 1.5F);
    simulator.doStep();
    assertNoCollisions(simulator);
    if (reachedGoal(simulator, goals)) {
      done = true;
      break;
    }
  }
  EXPECT_TRUE(done);
}

TEST(AvoidanceTest, NoSustainedOscillation) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> goals;
  simulator.addAgent(RVO::Vector2(-10.0F, 0.1F));
  goals.push_back(RVO::Vector2(10.0F, 0.1F));
  simulator.addAgent(RVO::Vector2(10.0F, -0.1F));
  goals.push_back(RVO::Vector2(-10.0F, -0.1F));

  int signFlips = 0;
  float prevNonZeroVx0 = 0.0F;
  for (int step = 0; step < 200; ++step) {
    setPreferredVelocities(&simulator, goals, 1.5F);
    simulator.doStep();
    assertNoCollisions(simulator);

    const float vx0 = simulator.getAgentVelocity(0U).x();
    if (std::fabs(vx0) > 0.05F) {
      if (prevNonZeroVx0 * vx0 < 0.0F) {
        ++signFlips;
      }
      prevNonZeroVx0 = vx0;
    }

    if (reachedGoal(simulator, goals)) {
      break;
    }
  }

  EXPECT_TRUE(reachedGoal(simulator, goals));
  EXPECT_LE(signFlips, 2);
}

TEST(AvoidanceTest, TwelveAgentsCircleSwap) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> goals;
  std::vector<float> startDistSq;
  for (std::size_t i = 0U; i < 12U; ++i) {
    const float angle = static_cast<float>(i) * (RVO_TWO_PI / 12.0F);
    const RVO::Vector2 pos(20.0F * std::cos(angle), 20.0F * std::sin(angle));
    const RVO::Vector2 offset(-0.3F * std::sin(angle), 0.3F * std::cos(angle));
    simulator.addAgent(pos + offset);
    goals.push_back(-pos);
    startDistSq.push_back(RVO::absSq(simulator.getAgentPosition(i) - goals[i]));
  }

  for (int step = 0; step < 80; ++step) {
    setPreferredVelocities(&simulator, goals, 1.5F);
    simulator.doStep();
    assertNoCollisions(simulator);
  }
  for (std::size_t i = 0U; i < 12U; ++i) {
    EXPECT_LT(RVO::absSq(simulator.getAgentPosition(i) - goals[i]),
              startDistSq[i]);
  }
}

TEST(AvoidanceTest, TightCrowdNoNaN) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  std::vector<RVO::Vector2> goals;
  for (std::size_t i = 0U; i < 12U; ++i) {
    const float angle = static_cast<float>(i) * (RVO_TWO_PI / 12.0F);
    const RVO::Vector2 pos(3.0F * std::cos(angle), 3.0F * std::sin(angle));
    simulator.addAgent(pos);
    goals.push_back(-pos);
  }

  for (int step = 0; step < 40; ++step) {
    setPreferredVelocities(&simulator, goals, 1.5F);
    simulator.doStep();
    for (std::size_t i = 0U; i < simulator.getNumAgents(); ++i) {
      const RVO::Vector2 &pos = simulator.getAgentPosition(i);
      const RVO::Vector2 &vel = simulator.getAgentVelocity(i);
      ASSERT_TRUE(std::isfinite(pos.x()) && std::isfinite(pos.y()));
      ASSERT_TRUE(std::isfinite(vel.x()) && std::isfinite(vel.y()));
    }
  }
}

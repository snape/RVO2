/*
 * SimulatorTest.cc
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

#include "RVO.h"

TEST(SimulatorTest, InitialState) {
  RVO::RVOSimulator simulator;
  simulator.setTimeStep(0.25F);

  EXPECT_EQ(simulator.getNumAgents(), 0U);
  EXPECT_FLOAT_EQ(simulator.getGlobalTime(), 0.0F);
  EXPECT_FLOAT_EQ(simulator.getTimeStep(), 0.25F);

  simulator.doStep();
  EXPECT_FLOAT_EQ(simulator.getGlobalTime(), 0.25F);
}

TEST(SimulatorTest, AgentDefaultsAndOverrides) {
  RVO::RVOSimulator simulator;
  EXPECT_EQ(simulator.addAgent(RVO::Vector2(0.0F, 0.0F)), RVO::RVO_ERROR);

  simulator.setAgentDefaults(15.0F, 10U, 10.0F, 5.0F, 1.5F, 2.0F);
  const std::size_t agent0 = simulator.addAgent(RVO::Vector2(1.0F, 2.0F));
  EXPECT_EQ(agent0, 0U);
  EXPECT_FLOAT_EQ(simulator.getAgentNeighborDist(agent0), 15.0F);
  EXPECT_EQ(simulator.getAgentMaxNeighbors(agent0), 10U);
  EXPECT_FLOAT_EQ(simulator.getAgentTimeHorizon(agent0), 10.0F);
  EXPECT_FLOAT_EQ(simulator.getAgentTimeHorizonObst(agent0), 5.0F);
  EXPECT_FLOAT_EQ(simulator.getAgentRadius(agent0), 1.5F);
  EXPECT_FLOAT_EQ(simulator.getAgentMaxSpeed(agent0), 2.0F);
  EXPECT_FLOAT_EQ(simulator.getAgentPosition(agent0).x(), 1.0F);
  EXPECT_FLOAT_EQ(simulator.getAgentPosition(agent0).y(), 2.0F);

  const std::size_t agent1 =
      simulator.addAgent(RVO::Vector2(3.0F, 4.0F), 20.0F, 5U, 8.0F, 4.0F, 1.0F,
                         3.0F, RVO::Vector2(0.5F, 0.0F));
  EXPECT_EQ(agent1, 1U);
  EXPECT_FLOAT_EQ(simulator.getAgentNeighborDist(agent1), 20.0F);
  EXPECT_EQ(simulator.getAgentMaxNeighbors(agent1), 5U);
  EXPECT_FLOAT_EQ(simulator.getAgentRadius(agent1), 1.0F);
  EXPECT_FLOAT_EQ(simulator.getAgentMaxSpeed(agent1), 3.0F);
  EXPECT_FLOAT_EQ(simulator.getAgentVelocity(agent1).x(), 0.5F);

  simulator.setAgentMaxSpeed(agent1, 4.0F);
  simulator.setAgentPosition(agent1, RVO::Vector2(5.0F, 6.0F));
  EXPECT_FLOAT_EQ(simulator.getAgentMaxSpeed(agent1), 4.0F);
  EXPECT_FLOAT_EQ(simulator.getAgentPosition(agent1).x(), 5.0F);
  EXPECT_FLOAT_EQ(simulator.getAgentPosition(agent1).y(), 6.0F);
}

TEST(SimulatorTest, SingleAgentFollowsPrefVelocity) {
  RVO::RVOSimulator simulator(0.25F, 15.0F, 10U, 5.0F, 5.0F, 1.0F, 2.0F);
  const std::size_t agent = simulator.addAgent(RVO::Vector2(0.0F, 0.0F));
  simulator.setAgentPrefVelocity(agent, RVO::Vector2(5.0F, 0.0F));

  for (int step = 0; step < 20; ++step) {
    simulator.doStep();
    EXPECT_NEAR(simulator.getAgentVelocity(agent).x(), 2.0F, 1e-4F);
    EXPECT_LE(RVO::abs(simulator.getAgentVelocity(agent)), 2.0F + 1e-4F);
    EXPECT_NEAR(simulator.getAgentPosition(agent).y(), 0.0F, 1e-4F);
  }

  EXPECT_GT(simulator.getAgentPosition(agent).x(), 0.0F);
}

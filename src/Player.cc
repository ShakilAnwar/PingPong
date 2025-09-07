//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU Lesser General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
// 
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
// GNU Lesser General Public License for more details.
// 
// You should have received a copy of the GNU Lesser General Public License
// along with this program.  If not, see http://www.gnu.org/licenses/.

#include "Player.h"

Define_Module(Player);

//Define the two state of the simulation.
#define ALICE_SEND_BALL 100
#define BOB_SEND_BALL 101

void Player::initialize() {

//    if statBall is equal to true. We set that the ball in the initialize function at simulation time 0 (Zero).
    if (par("startBall").boolValue() == true) {
        EV << "Ball in the initialization state at" << simTime() << "\n";
        cMessage *msg = new cMessage("ball in the initialize function");
        scheduleAt(simTime(), msg);

//      After the ball in the initialized state. Alice starts the simulation by sending the ball to Bob.
        cMessage *msg_new = new cMessage("Ball is send by Alice");
        msg_new->setKind(ALICE_SEND_BALL);
        EV << "Alice send the ball at " << simTime()  << "\n";
        send(msg_new, "gate_najmol$o");
    }
}

void Player::handleMessage(cMessage *msg) {

//  Bob received the ball and check the her Ball Drop Rate with coin flip.
    if (msg->getKind() == ALICE_SEND_BALL) {
//      In the coin flip there is two integer outcome is possible.
        double coin_result = intuniform(0, 1);
        double bob_ballDropRate = par("ballDropRate");

//      Compare with ball drop rate, If smaller ball is dropped and the message is deleted.
        if (coin_result < bob_ballDropRate) {
            EV << "Ball is Dropped and end the on Bob side at " << simTime() << "\n";
//          End the game with delete the msg.
            delete msg;
        }
//      If the result is higher or smaller ball is again send back.
        else {
            cMessage *msg_new = new cMessage("Bob send the ball");
            msg_new->setKind(BOB_SEND_BALL);
            EV << "Bob again send the ball " << simTime() << "\n";
            sendDelayed(msg_new, uniform(0.1, 1), "gate_najmol$o");
        }
    }
//  Bob received the ball and check the her Ball Drop Rate with coin flip.
    if (msg->getKind() == BOB_SEND_BALL) {
        double coin_result = intuniform(0, 1);
        double alice_ballDropRate = par("ballDropRate");
//      Compare with ball drop rate, If smaller ball is dropped and the message is deleted.
        if (coin_result < alice_ballDropRate) {
            EV << "Ball is Dropped and end the on Alice side at " << simTime() << "\n";
//          End the game with delete the msg.
            delete msg;
        }
//      If the result is higher or smaller ball is again send back.
        else {
            cMessage *msg_new = new cMessage("Alice send the ball");
            msg_new->setKind(ALICE_SEND_BALL);
            EV << "Alice again send the ball " << simTime() << "\n";
            sendDelayed(msg_new, uniform(0.1, 1), "gate_najmol$o");
        }
    }
}


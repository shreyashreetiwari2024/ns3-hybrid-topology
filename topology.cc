/*
 * Hybrid Topology (Visual Fix)
 * * Topologies: Star, Tree, Ring, Mesh, Bus
 * FIX: 'Bus' implemented as Daisy-Chain P2P to ensure connection lines appear in NetAnim.
 *
 */

#include "ns3/core-module.h"
#include "ns3/network-module.h"
#include "ns3/csma-module.h"
#include "ns3/point-to-point-module.h"
#include "ns3/internet-module.h"
#include "ns3/netanim-module.h"
#include "ns3/mobility-module.h"

using namespace ns3;

int main (int argc, char *argv[])
{
  CommandLine cmd;
  cmd.Parse (argc, argv);

  // ----------------------------------------------------------------------
  // 1. Create Node Containers
  // ----------------------------------------------------------------------
  NodeContainer starNodes;
  starNodes.Create (5); // 1 Hub (Node 0) + 4 Leaves

  NodeContainer busNodes;
  busNodes.Create (5);  // Line of 5 nodes

  NodeContainer ringNodes;
  ringNodes.Create (6); // Circle of 6 nodes

  NodeContainer treeNodes;
  treeNodes.Create (7); // 1 Root, 2 L1, 4 L2

  NodeContainer meshNodes;
  meshNodes.Create (4); // 2x2 Grid

  // The Central Hub (We use the Star Hub as the core router)
  Ptr<Node> centralHub = starNodes.Get(0);

  // ----------------------------------------------------------------------
  // 2. Install Network Stack
  // ----------------------------------------------------------------------
  InternetStackHelper stack;
  stack.Install (starNodes);
  stack.Install (busNodes);
  stack.Install (ringNodes);
  stack.Install (treeNodes);
  stack.Install (meshNodes);

  // ----------------------------------------------------------------------
  // 3. Define Link Types
  // ----------------------------------------------------------------------
  PointToPointHelper p2p;
  p2p.SetDeviceAttribute ("DataRate", StringValue ("5Mbps"));
  p2p.SetChannelAttribute ("Delay", StringValue ("2ms"));

  // ----------------------------------------------------------------------
  // 4. Build Topologies
  // ----------------------------------------------------------------------

  // --- A. STAR TOPOLOGY (Center) ---
  // Connect Hub(0) to Leaves(1-4)
  for (uint32_t i = 1; i < starNodes.GetN(); ++i)
    {
      p2p.Install(starNodes.Get(0), starNodes.Get(i));
    }

  // --- B. BUS TOPOLOGY (Bottom) ---
  // *VISUAL FIX*: Connecting nodes 0-1-2-3-4 in a chain to draw lines.
  for (uint32_t i = 0; i < busNodes.GetN() - 1; ++i)
    {
      p2p.Install(busNodes.Get(i), busNodes.Get(i + 1));
    }
  // Connect Bus (Middle Node) to Central Hub
  p2p.Install(centralHub, busNodes.Get(2));

  // --- C. RING TOPOLOGY (Right) ---
  // Connect 0-1, 1-2, ..., Last-0
  for (uint32_t i = 0; i < ringNodes.GetN(); ++i)
    {
      Ptr<Node> n1 = ringNodes.Get(i);
      Ptr<Node> n2 = ringNodes.Get((i + 1) % ringNodes.GetN()); // Wrap around
      p2p.Install(n1, n2);
    }
  // Connect Ring (Node 0) to Central Hub
  p2p.Install(centralHub, ringNodes.Get(0));

  // --- D. TREE TOPOLOGY (Top) ---
  // Root(0) -> L1(1,2) -> L2(3,4) & (5,6)
  p2p.Install(treeNodes.Get(0), treeNodes.Get(1));
  p2p.Install(treeNodes.Get(0), treeNodes.Get(2));
  p2p.Install(treeNodes.Get(1), treeNodes.Get(3));
  p2p.Install(treeNodes.Get(1), treeNodes.Get(4));
  p2p.Install(treeNodes.Get(2), treeNodes.Get(5));
  p2p.Install(treeNodes.Get(2), treeNodes.Get(6));
  // Connect Tree Root to Central Hub
  p2p.Install(centralHub, treeNodes.Get(0));

  // --- E. MESH TOPOLOGY (Left) ---
  // Full mesh: Every node connects to every other node
  for (uint32_t i = 0; i < meshNodes.GetN(); ++i)
    {
      for (uint32_t j = i + 1; j < meshNodes.GetN(); ++j)
        {
          p2p.Install(meshNodes.Get(i), meshNodes.Get(j));
        }
    }
  // Connect Mesh (Node 1) to Central Hub
  p2p.Install(centralHub, meshNodes.Get(1));


  // ----------------------------------------------------------------------
  // 5. Positioning (NetAnim Layout)
  // ----------------------------------------------------------------------
  MobilityHelper mobility;
  mobility.SetMobilityModel ("ns3::ConstantPositionMobilityModel");
  
  mobility.Install(starNodes);
  mobility.Install(busNodes);
  mobility.Install(ringNodes);
  mobility.Install(treeNodes);
  mobility.Install(meshNodes);

  // --- Star (Center) ---
  starNodes.Get(0)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(50.0, 50.0, 0)); // Hub
  starNodes.Get(1)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(45.0, 45.0, 0));
  starNodes.Get(2)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(55.0, 45.0, 0));
  starNodes.Get(3)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(45.0, 55.0, 0));
  starNodes.Get(4)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(55.0, 55.0, 0));

  // --- Bus (Bottom Line) ---
  // Placed at Y=80, spaced evenly
  for (uint32_t i = 0; i < busNodes.GetN(); ++i)
  {
      busNodes.Get(i)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(30.0 + (i*10), 80.0, 0));
  }

  // --- Ring (Right Circle) ---
  ringNodes.Get(0)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(80.0, 50.0, 0)); 
  ringNodes.Get(1)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(85.0, 45.0, 0)); 
  ringNodes.Get(2)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(90.0, 50.0, 0)); 
  ringNodes.Get(3)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(90.0, 60.0, 0)); 
  ringNodes.Get(4)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(85.0, 65.0, 0)); 
  ringNodes.Get(5)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(80.0, 60.0, 0)); 

  // --- Tree (Top Triangle) ---
  treeNodes.Get(0)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(50.0, 10.0, 0)); // Root
  treeNodes.Get(1)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(40.0, 20.0, 0)); 
  treeNodes.Get(2)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(60.0, 20.0, 0)); 
  treeNodes.Get(3)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(35.0, 30.0, 0)); 
  treeNodes.Get(4)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(45.0, 30.0, 0)); 
  treeNodes.Get(5)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(55.0, 30.0, 0)); 
  treeNodes.Get(6)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(65.0, 30.0, 0)); 

  // --- Mesh (Left Box) ---
  meshNodes.Get(0)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(10.0, 45.0, 0));
  meshNodes.Get(1)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(20.0, 45.0, 0));
  meshNodes.Get(2)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(10.0, 55.0, 0));
  meshNodes.Get(3)->GetObject<ConstantPositionMobilityModel>()->SetPosition(Vector(20.0, 55.0, 0));

  // ----------------------------------------------------------------------
  // 6. Generate NetAnim XML
  // ----------------------------------------------------------------------
  AnimationInterface anim ("hybrid_topology_fixed.xml");
  
  // Update descriptions for clarity in the visualizer
  anim.UpdateNodeDescription(starNodes.Get(0), "Central Hub");
  anim.UpdateNodeDescription(busNodes.Get(2), "Bus Anchor");
  
  Simulator::Run ();
  Simulator::Destroy ();
  return 0;
}
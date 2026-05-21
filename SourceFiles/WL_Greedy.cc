#include "WL_Greedy.hh"
#include <algorithm>
#include <cmath>

void GreedyWLSolver(const WL_Input& in, WL_Output& out)
{
  // insert code for naive greedy solver

  /* Assignment 2   
  for (unsigned s = 0; s < in.Stores(); s++)
  {
    unsigned store_demand = in.AmountOfGoods(s);
    bool assigned = false;
    
    // Try to find the first feasible warehouse
    for (unsigned w = 0; w < in.Warehouses(); w++)
    {
      if (out.ResidualCapacity(w) >= store_demand)
      {
        // Warehouse w is feasible - assign the entire store to it
        out.FullAssign(s, w);
        assigned = true;
        break;
      }
    }
    
    // If no feasible warehouse found, assign to warehouse 0
    if (!assigned)
    {
      out.FullAssign(s, 0);
    }
  }
  */


  // Assignment 3 - (94763 wlp200; 121856 wlp300; 655782 wlp2000)
  // Se aprissi il magazzino W, chi ci metterei dentro per renderlo il più redditizio possibile?

  // Struttura x assegnazioni temporanee
  struct Assignment
  {
    unsigned store; // ID del negozio che stiamo considerando di assegnare
    unsigned amount; //quantità che simuleremmo di assegnare da questo negozio a quel magazzino se lo aprissimo
  };

  vector<bool> is_open(in.Warehouses(), false);

  // inizio loop principale
  while (out.UnassignedDemand() > 0)                   // finché c'è domanda da soddisfare
  {
    double best_avg_cost = 1e18;
    int best_warehouse = -1;
    vector<Assignment> best_assignments;

    // Valutiamo tutti i magazzini con capacità residua
    for (unsigned w = 0; w < in.Warehouses(); w++) 
    {
      if (out.ResidualCapacity(w) == 0) continue;

      // Creiamo una lista dei negozi che hanno ancora bisogno di merce
      vector<unsigned> available_stores;
      for (unsigned s = 0; s < in.Stores(); s++) 
        available_stores.push_back(s);

      // ordiniamo i negozi dal più economico al più costoso da trasportare VERSO QUESTO SPECIFICO magazzino 'w'
      // sort(inizio, fine) + lambda espression per ordinamento personalizzato
      sort(available_stores.begin(), available_stores.end(), [&](unsigned a, unsigned b)
        {
          return in.SupplyCost(a, w) < in.SupplyCost(b, w);
          // il negozio a deve essere messo prima del negozio b SE il costo di trasporto dal negozio a al magazzino w è 
          // MINORE del costo di trasporto dal negozio b al magazzino w
        });

      unsigned sim_capacity = out.ResidualCapacity(w);
      long long transport_cost = 0;
      unsigned assigned_amount = 0;
      vector<Assignment> temp_assignments;

      // Simuliamo di riempire il magazzino con i negozi migliori per lui
      for (unsigned s : available_stores) 
      {
        if (sim_capacity == 0) break;

        unsigned amount = min(out.ResidualAmount(s), sim_capacity);
        
        if (amount > 0) 
        {
          transport_cost += (long long)amount * in.SupplyCost(s, w); // Costo totale di trasporto se assegnassimo questa quantità da questo negozio a questo magazzino
          assigned_amount += amount; // agg cnt totale assegnato in questa simulazione
          sim_capacity -= amount; // agg capacità residua simulata
          temp_assignments.push_back({s, amount}); // Salva il piano di cosa assegnerai se scegli questo magazzino
        }
      }

      // Calcoliamo il Costo Medio per Unità di questa simulazione
      if (assigned_amount > 0) 
      {
        double avg_cost = (double)((is_open[w] ? 0 : in.FixedCost(w)) + transport_cost) / (double)assigned_amount;

        if (avg_cost < best_avg_cost)
        {
          best_avg_cost = avg_cost;
          best_warehouse = w;
          best_assignments = temp_assignments;
          }
        }
      }

    // Safety check nel caso estremo in cui la capacità totale non basti per la domanda
    if (best_warehouse == -1) break;

    // Apriamo il magazzino vincitore
    if (!is_open[best_warehouse])
    is_open[best_warehouse] = true;

    // Registriamo nell'output tutte le assegnazioni del magazzino vincitore
    for (const auto& assign : best_assignments) 
    {
      out.Assign(assign.store, best_warehouse, assign.amount);
      out.DecrementUnassignedDemand(assign.amount);
    }
  }
}
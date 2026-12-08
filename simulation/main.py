from static_parameters import *
from simulation import *
from graphs import *
from optimization import *

def Main():

    rocket1 = Rocket(
        tank_outer_radius=0.049,
        tank_wall_thickness=0.001,
        tank_height=1.5,
        nozzle_radius=0.0059,
        initial_tank_pressure=2000000,
        initial_water_ratio=0.3,
        payload_mass=1.5
        )
    
    standard_environment = Environment()

    sim = Simulation(rocket1, standard_environment)

    
    #optimization1 = singleParameterOptimization(rocket1, standard_environment, "initial_water_ratio", [0.0, 0.80])
    #optimization_result1 = optimization1.run(number_of_points=50)

    #optimization2 = singleParameterOptimization(rocket1, standard_environment, "tank_outer_radius", [0.04, 0.1])
    #optimization_result2 = optimization2.run(number_of_points=50)

    #opt_graph = Graph("tank_outer_radius", "max_height", optimization_result2)
    #opt_graph.show()
    

    
    result = sim.run(["height", "thrust"])

    #thrust_graph = TimeGraph("thrust", result)
    height_graph = TimeGraph("height", result)

    height_graph.show()
    
    print(rocket1.dry_mass)
    
    

    



Main()
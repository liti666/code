class Station:
    def __init__(self, station_number):
        self.station_number = station_number

    def __str__(self):
        return str(self.station_number)  

def PRINT_STATIONS_INCREASING(stations):
   
    if not stations:
        return
    min_station = None
    min_station_index = -1
    min_station_number = float('inf')

    for i in range(len(stations)):
        if stations[i].station_number < min_station_number:
            min_station_number = stations[i].station_number
            min_station = stations[i]
            min_station_index = i

    print(min_station) 

    remaining_stations = stations[:min_station_index] + stations[min_station_index+1:]
    PRINT_STATIONS_INCREASING(remaining_stations)

stations_list = [
    Station(5),
    Station(1),
    Station(3),
    Station(2),
    Station(4)
]

print("Station numbers in increasing order:")
PRINT_STATIONS_INCREASING(stations_list)
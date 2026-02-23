CXX = g++
CXXFLAGS = -std=c++17
LDFLAGS = -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
SOURCES = main.cpp Game.cpp Object.cpp Moveable.cpp Static.cpp Zombies.cpp Greenplants.cpp Potatos.cpp Sunflowers.cpp SnowPea.cpp Bullets.cpp Sun.cpp Card.cpp AssetManager.cpp Lawnmower.cpp
OBJECTS = $(SOURCES:.cpp=.o)
TARGET = pvz_game

all: $(TARGET)

$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

%.o: %.cpp
	$(CXX) -c $(CXXFLAGS) -o $@ $<

clean:
	rm -f $(OBJECTS) $(TARGET)
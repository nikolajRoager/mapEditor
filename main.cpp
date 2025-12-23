#include <cmath>
#include <iostream>
#include <vector>
#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <filesystem>
#include <future>
#include <map>

#include "city.h"
#include "countryball.h"
#include "country.h"
#include "jsonClient.h"
#include "mapData.h"
#include "texwrap.h"
#include "uiButton.h"
#include "uiContainer.h"
#include "uiListLine.h"
#include "uiTextLine.h"
#include "uiTexture.h"


namespace fs = std::filesystem;

#include "tile.h"


//AI generated code to convert an angle to degrees, minutes, seconds
struct DMS {
    int degrees;
    int minutes;
    int seconds;
    char direction;
};
DMS toDMS(double value, bool isLatitude)
{
    DMS dms;

    dms.direction = (value >= 0)
        ? (isLatitude ? 'S' : 'E')
        : (isLatitude ? 'N' : 'W');

    value = std::abs(value);

    dms.degrees = static_cast<int>(value);
    double fractional = (value - dms.degrees) * 60.0;

    dms.minutes = static_cast<int>(fractional);
    dms.seconds = (fractional - dms.minutes) * 60.0;

    return dms;
}


int main() {
    //The window we'll be rendering to
    SDL_Window* window=nullptr;
    //The window renderer
    SDL_Renderer* renderer=nullptr;
    TTF_Font* font=nullptr;

    //Limited scope, ensures that textures' destructor gets called BEFORE we unload the renderer
    {

        if( SDL_Init( SDL_INIT_VIDEO | SDL_INIT_AUDIO ) < 0 )
        {
            std::cout<<( "SDL_Init Error: " + std::string( SDL_GetError() ) )<<std::endl;
            return 1;
        }

        SDL_SetHint( SDL_HINT_RENDER_SCALE_QUALITY, "1" );

        SDL_DisplayMode DM;
        SDL_GetCurrentDisplayMode(0, &DM);
        int windowWidthPx = DM.w;
        int windowHeightPx = DM.h;
        int mouseXPx=0, mouseYPx=0;

        //Everything in here is setup
        {
            window = SDL_CreateWindow( "I can write whatever I want here, and nobody can stop me! HA HA HA", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, windowWidthPx, windowHeightPx, SDL_WINDOW_SHOWN | SDL_WINDOW_MAXIMIZED | SDL_WINDOW_RESIZABLE);
            if( window == nullptr) {
                std::cout<<( "Window could not be created! SDL Error:" + std::string( SDL_GetError() ) )<<std::endl;
                return 1;
            }
            //Create vsynced renderer for window
            renderer = SDL_CreateRenderer( window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC );
            if( renderer == nullptr)
            {
                std::cout<<( "Renderer could not be created! SDL Error: "+ std::string(SDL_GetError()) )<<std::endl;
                return 1;
            }

            //Initialize renderer color
            SDL_SetRenderDrawColor( renderer, 0xFF, 0xFF, 0xFF, 0xFF );

            //Initialize PNG loading
            int imgFlags = IMG_INIT_PNG | IMG_INIT_JPG;
            if( !( IMG_Init( imgFlags ) & imgFlags ) )
            {
                std::cout<<( "SDL_image could not initialize! SDL Error:" + std::string( SDL_GetError() ) )<<std::endl;
                return 1;
            }

            if( Mix_OpenAudio( 44100, MIX_DEFAULT_FORMAT, 2, 2048 ) < 0 ) {
                std::cout<<( "SDL_mixer could not initialize! SDL Error:" + std::string( Mix_GetError() ) )<<std::endl;
                return 1;
            }


            if (TTF_Init()==-1) {
                std::cout<<( "SDL_TTF could not initialize! SDL Error:" + std::string( SDL_GetError() ) )<<std::endl;
                return 1;
            }

            fs::path path = fs::path("assets")/"AtkinsonHyperlegible-Regular.ttf";
            font=TTF_OpenFont( path.string().c_str(), 24 );
            if (font==nullptr) {
                std::cout<<("Failed to load font Montserrat-Regular.ttf, error "+std::string(TTF_GetError())+"")<<std::endl;
                return 1;
            }

            SDL_GetMouseState( &mouseXPx, &mouseYPx );
        }//End of setup



        //Each tile is 512x512 pixels
        int tileSize = 512;
        //My true grid width is 32 For a total of 16384x16384 pixels
        int gridWidth=32;
        double scaleExponent=0.0;
        double maxScaleExponent=2.0;
        double minScaleExponent=-6.0;//Must be so gridWidth=(2^(-minScaleExponent-1))


        std::atomic<int> processedAssets = 0;

        std::vector<tile> tiles;
        std::vector<std::future<tile>> futureTiles;
        std::vector<city> cities;

        std::cout<<"Loading"<<std::endl;
        int zoomLvl=0;
        //Set up functions for asynchronously loading pngs
        for (int n = 1; n <= gridWidth; n*=2) {
            for (int x = 0; x < gridWidth/n; x++)
                for (int y = 0; y < gridWidth/n; y++) {
                    futureTiles.push_back( std::async(std::launch::async, [=, &processedAssets] {
                        try {
                            std::string fileName = "tile_"+std::to_string(zoomLvl)+"_"+std::to_string(y)+"_"+std::to_string(x)+".png";
                            tile t =tile(fileName,tileSize*x*n, tileSize*y*n, tileSize*n, tileSize*n,1.0/(2*n) ,n==1 ? std::pow(2.0,maxScaleExponent): 1.0/n );
                            ++processedAssets;
                            return t;
                        }
                        catch( std::exception& e ) {
                            ++processedAssets;//It was certainly processed, even if the outcome isn't what we wanted
                            throw;
                        }
                    }));
                }
            zoomLvl++;
        }
        int totalAssets = futureTiles.size();

        //Load textures IN THE MAIN THREAD, MUST BE IN THE MAIN THREAD, DO NOT MULTITHREAD!!!!!
        //YES, this causes LAG, but loading textures outside the main thread causes CRASHES (way worse than lag)
        texwrap ballInWater(fs::path("assets")/"ballInWater.png",renderer);
        std::vector<country> countries;

        //Load UI related stuff
        texwrap cityTexture(fs::path("assets")/"city.png",renderer);
        texwrap coreTexture(fs::path("assets")/"core.png",renderer);


        texwrap uiBackground(fs::path("assets")/"ui"/"uiBackground.png",renderer);
        texwrap uiLeftButtonTexture (fs::path("assets")/"ui"/"leftButton.png",renderer);
        texwrap uiRightButtonTexture (fs::path("assets")/"ui"/"rightButton.png",renderer);
        texwrap uiEditButtonTexture(fs::path("assets")/"ui"/"editButton.png",renderer);
        //The font doesn't support the Euro symbol
        texwrap euroTexture (fs::path("assets")/"euro.png",renderer);


        //Country loading is not thread safe, because it includes textures
        //Load all country paths first so we put them in alphabetic order
        {
            std::vector<fs::directory_entry> countryPaths;
            for (const auto& entry : fs::directory_iterator(fs::path("assets")/"countryballs")) {
                if (entry.is_directory())
                    countryPaths.push_back(entry);
            }

            std::sort(countryPaths.begin(), countryPaths.end(),
                      [](const fs::directory_entry& a,
                         const fs::directory_entry& b)
                      {
                          return a.path().filename() < b.path().filename();
                      });

            for (const auto& entry : countryPaths)
            {
                fs::path countryPath = entry.path();
                countries.emplace_back(countryPath,ballInWater,renderer);
            }
        }

        //Also load cities, this MUST happen after countries
        //TODO, consider multithreading this
        {
            jsonClient importer("cities.json");
            try {
                importer.load(cities,countries);

                //Count which countries have how many cities and cores
                std::vector<int> countriesCitiesOwners;
                std::vector<int> countriesCitiesCores;

                for (int i = 0; i < countries.size(); i++) {
                    countriesCitiesCores.push_back(0);
                    countriesCitiesOwners.push_back(0);
                }
                for (const city& city : cities) {
                    countriesCitiesOwners[city.getOwner()]++;
                    countriesCitiesCores[city.getCore()]++;
                }

                std::cout<<"Balance of power"<<std::endl;
                for (int i = 0; i < countries.size(); i++) {
                    if (countriesCitiesOwners[i]!=0 || countriesCitiesCores[i]!=0)
                        std::cout<<countries[i].getName()<<" owns "<<countriesCitiesOwners[i]<<" provinces and has "<<countriesCitiesCores[i]<<" cores"<<std::endl;
                }
            }
            catch (std::exception& e) {
                std::cout<<"Could not load cities: "<<e.what()<<std::endl;
                std::cout<<"Continuing with empty map"<<std::endl;
            }
        }









        //Two bespoke futures for loading additional map data (individually slower than the tiles)
        std::future<mapData> futureMovementPenalties=std::async(std::launch::async,[=,&processedAssets] {
            try {
                mapData movementPenalties("movementPenalties",tileSize*gridWidth,tileSize*gridWidth);
                ++processedAssets;
                return movementPenalties;
            }
            catch( std::exception& e ) {
                ++processedAssets;
                throw;
            }
        });
        totalAssets++;
        std::future<mapData> futureWatermap=std::async(std::launch::async,[=,&processedAssets] {
            try {
                mapData watermap("watermap",tileSize*gridWidth,tileSize*gridWidth);
                ++processedAssets;
                return watermap;
            }
            catch( std::exception& e ) {
                ++processedAssets;
                throw;
            }
        });
        totalAssets++;

        //Display a loading bar
        int previousProcessedAssets = processedAssets;
        texwrap processedAssetsText(std::to_string(processedAssets)+"/"+std::to_string(totalAssets),renderer,font,255,0,0);
        while (processedAssets < totalAssets) {

            //Respond to window resize events;
            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_WINDOWEVENT) {
                    switch( event.window.event ) {
                        case SDL_WINDOWEVENT_SIZE_CHANGED:
                            windowWidthPx = event.window.data1;
                            windowHeightPx = event.window.data2;
                            break;
                        default:
                            break;
                    }
                }
            }

            SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00);
            SDL_RenderClear( renderer );



            SDL_Rect loadingBarRect = { 0, windowHeightPx/2, (windowWidthPx*processedAssets)/totalAssets,  windowHeightPx/4};
            SDL_SetRenderDrawColor(renderer, 0x00, 0xFF, 0x00, 0xFF);

            SDL_RenderFillRect( renderer, &loadingBarRect );

            if (processedAssets!=previousProcessedAssets) {
                previousProcessedAssets = processedAssets;
                processedAssetsText=texwrap (std::to_string(processedAssets)+"/"+std::to_string(totalAssets),renderer,font,255,0,0);
            }
            processedAssetsText.render(windowWidthPx/2,windowHeightPx/2,renderer);

            SDL_RenderPresent( renderer );
        }

        std::cout<<"Collecting tiles"<<std::endl;

        tiles.reserve(futureTiles.size());
        //Collect the loaded tiles
        for (auto& future : futureTiles)
            try {
                tiles.push_back(future.get());
            }
        catch (std::exception& e) {
            std::cout << e.what() << std::endl;
            tiles.clear();
            countries.clear();

            ballInWater.clear();
            cityTexture.clear();
            coreTexture.clear();
            uiBackground.clear();
            uiLeftButtonTexture.clear();
            uiRightButtonTexture.clear();
            processedAssetsText.clear();
            uiEditButtonTexture.clear();
            euroTexture .clear();

            //Delete everything
            {
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                TTF_CloseFont(font);
                TTF_Quit();
                IMG_Quit();
                SDL_Quit();
            }
            return 1;
        }



        std::cout<<"Collecting mapdata"<<std::endl;
        mapData movementPenalties;
        mapData watermap;
        try {
            movementPenalties=futureMovementPenalties.get();
            watermap = futureWatermap.get();
        }
        catch( std::exception& e ) {
            std::cout << e.what() << std::endl;
            tiles.clear();
            countries.clear();
            //Delete everything
            {
                SDL_DestroyRenderer(renderer);
                SDL_DestroyWindow(window);
                TTF_CloseFont(font);
                TTF_Quit();
                IMG_Quit();
                SDL_Quit();
            }
            return 1;
        }



        int selectedCountry = 0;
        //By default, nothing is selected
        int selectedCity = -1;


        //Set up the UI
        uiContainer nothingSelectedContainer(uiContainer::RIGHT,0,uiBackground);
        nothingSelectedContainer.addTextLine("Shift+Left click to add city, right click to select",renderer,font);

        std::shared_ptr<uiButton> decrementCountryButtonComponent=std::make_shared<uiButton>(uiLeftButtonTexture);
        std::shared_ptr<uiButton> incrementCountryButtonComponent=std::make_shared<uiButton>(uiRightButtonTexture);
        std::shared_ptr<uiTextLine> selectedCountryNameComponent=std::make_shared<uiTextLine>(countries[selectedCountry].getName(),renderer,font);
        std::shared_ptr<uiTexture> selectedCountryFlagComponent=std::make_shared<uiTexture>(countries[selectedCountry].getFlag());
        {
            std::shared_ptr<uiComponent> ownerIs=std::make_shared<uiTextLine>("Selected country: ",renderer,font);

            auto ownerIsLineComponent=std::make_shared<uiListLine>(
            std::vector<std::shared_ptr<uiComponent>>
            {ownerIs,decrementCountryButtonComponent, selectedCountryFlagComponent,selectedCountryNameComponent,incrementCountryButtonComponent});

            nothingSelectedContainer.addComponent(ownerIsLineComponent);
        }

        uiContainer editCityContainer(uiContainer::RIGHT,0,uiBackground);
        editCityContainer.addTextLine("Selected city",renderer,font);
        editCityContainer.addTextLine("Shift right-click neighbours",renderer,font);
        std::shared_ptr<uiTextLine> selectedCityNameComponent=std::make_shared<uiTextLine>("null",renderer,font);
        std::shared_ptr<uiTextLine> selectedCityProvinceNameComponent=std::make_shared<uiTextLine>("null",renderer,font);

        std::shared_ptr<uiButton> selectedCityNameEditButtonComponent=std::make_shared<uiButton>(uiEditButtonTexture);
        std::shared_ptr<uiButton> selectedCityProvinceNameEditButtonComponent=std::make_shared<uiButton>(uiEditButtonTexture);

        std::shared_ptr<uiTextLine> selectedCityProvinceIncomeEurosComponent=std::make_shared<uiTextLine>("null",renderer,font);


        std::shared_ptr<uiButton> selectedCityDecrementOwnerButtonComponent=std::make_shared<uiButton>(uiLeftButtonTexture);
        std::shared_ptr<uiTexture> selectedCityOwnerFlagComponent=std::make_shared<uiTexture>(countries[selectedCountry].getFlag());
        std::shared_ptr<uiTextLine> selectedCityOwnerNameComponent=std::make_shared<uiTextLine>("null",renderer,font);
        std::shared_ptr<uiButton> selectedCityIncrementOwnerButtonComponent=std::make_shared<uiButton>(uiRightButtonTexture);

        std::shared_ptr<uiButton> selectedCityDecrementCoreButtonComponent=std::make_shared<uiButton>(uiLeftButtonTexture);
        std::shared_ptr<uiTexture> selectedCityCoreFlagComponent=std::make_shared<uiTexture>(countries[selectedCountry].getFlag());
        std::shared_ptr<uiTextLine> selectedCityCoreNameComponent=std::make_shared<uiTextLine>("null",renderer,font);
        std::shared_ptr<uiButton> selectedCityIncrementCoreButtonComponent=std::make_shared<uiButton>(uiRightButtonTexture);


        {
            std::shared_ptr<uiComponent> cityNameIs = std::make_shared<uiTextLine>("City name: ",renderer,font);
            auto cityNameLine=std::make_shared<uiListLine>(
            std::vector<std::shared_ptr<uiComponent>>
            {cityNameIs,selectedCityNameComponent,selectedCityNameEditButtonComponent});
            editCityContainer.addComponent(cityNameLine);

            std::shared_ptr<uiComponent> provinceNameIs = std::make_shared<uiTextLine>("Province name: ",renderer,font);
            auto provinceNameLine=std::make_shared<uiListLine>(
            std::vector<std::shared_ptr<uiComponent>>
            {provinceNameIs,selectedCityProvinceNameComponent,selectedCityProvinceNameEditButtonComponent});
            editCityContainer.addComponent(provinceNameLine);

            std::shared_ptr<uiComponent> provinceIncome=std::make_shared<uiTextLine>("Province income: ",renderer,font);
            std::shared_ptr<uiComponent> euroTextureComponent=std::make_shared<uiTexture>(euroTexture);
            auto provinceIncomeLine=std::make_shared<uiListLine>(
            std::vector<std::shared_ptr<uiComponent>>
            {provinceIncome,euroTextureComponent,selectedCityProvinceIncomeEurosComponent});
            editCityContainer.addComponent(provinceIncomeLine);


            std::shared_ptr<uiComponent> ownerIs=std::make_shared<uiTextLine>("Owner: ",renderer,font);
            auto ownerIsLineComponent=std::make_shared<uiListLine>(
            std::vector<std::shared_ptr<uiComponent>>
            {ownerIs,selectedCityDecrementOwnerButtonComponent, selectedCityOwnerFlagComponent,selectedCityOwnerNameComponent,selectedCityIncrementOwnerButtonComponent});
            editCityContainer.addComponent(ownerIsLineComponent);

            std::shared_ptr<uiComponent> coreIs=std::make_shared<uiTextLine>("Core: ",renderer,font);
            auto coreIsLineComponent=std::make_shared<uiListLine>(
            std::vector<std::shared_ptr<uiComponent>>
            {coreIs,selectedCityDecrementCoreButtonComponent,selectedCityCoreFlagComponent,selectedCityCoreNameComponent,selectedCityIncrementCoreButtonComponent});
            editCityContainer.addComponent(coreIsLineComponent);

        }







        std::cout<<"Loaded"<<std::endl;
        double screenMinX=0, screenMinY=0;
        double scale=1.0;

        uint32_t pmillis=SDL_GetTicks();
        bool quit = false;
        bool leftPressed=false;
        bool rightPressed=false;
        bool upPressed=false;
        bool downPressed=false;
        bool zoomInPressed=false;
        bool zoomOutPressed=false;

        bool sPressed=false;
        bool prevSPressed=false;

        bool vPressed=false;
        bool prevVPressed=false;

        bool rightMouseDown=false;
        bool prevRightMouseDown=false;
        bool leftMouseDown=false;
        bool prevLeftMouseDown=false;

        bool enterPressed=false;
        bool prevEnterPressed=false;
        bool escapePressed=false;
        bool prevEscapePressed=false;

        bool shiftPressed=false;
        bool ctrlPressed=false;

        bool isTyping=false;
        std::string typingInput="";

        enum typingTarget {BASE_NAME,PROVINCE_NAME};
        typingTarget currentTypingTarget=BASE_NAME;

        int scroll=0;

        enum editorMode {ADDBASE,EDITBASE};
        editorMode currentMode=editorMode::ADDBASE;





        //TODO, for modability, this should be loaded from a file
        //For calculating longitude and latitude
        int mapHeight = 16384;
        int mapWidth = mapHeight;

        //TODO, this too should be loaded from a file
        //This roughly coincides with Europe, my favourite continent
        double long0 = -13;
        double long1 = +44;
        double lat0 =-75;
        double lat1 =lat0+long1-long0;

        double mouseXWorld = ((mouseXPx+screenMinX)/scale);
        double mouseYWorld = ((mouseYPx+screenMinY)/scale);


        double facX = mouseXWorld / mapWidth;
        double facY = mouseYWorld / mapHeight;
        double longitude = long0*(1-facX) + long1*facX;
        double latitude = lat0*(1-facY) + lat1*facY;

        DMS longitudeFormatted = toDMS(longitude,false);
        DMS latitudeFormatted = toDMS(latitude,true);

        std::string longitudeLatitudeString =
            std::to_string(latitudeFormatted.degrees)+"° "+std::to_string(latitudeFormatted.minutes)+"' "+std::to_string(static_cast<int> (latitudeFormatted.seconds))+"'' "+latitudeFormatted.direction+" "+
            std::to_string(longitudeFormatted.degrees)+"° "+std::to_string(longitudeFormatted.minutes)+"' "+std::to_string(static_cast<int> (longitudeFormatted.seconds))+"'' "+longitudeFormatted.direction;
        texwrap longitudeLatitudeText (longitudeLatitudeString,renderer,font);



        while (!quit) {
            unsigned int millis = SDL_GetTicks();
            //True only when the mouse or the camera has moved
            bool updateLongitudeLatitude=false;

            SDL_Event event;
            while (SDL_PollEvent(&event)) {
                if (event.type == SDL_QUIT) {
                    quit = true;
                }
                if (event.type == SDL_WINDOWEVENT) {
                    switch( event.window.event ) {
                        case SDL_WINDOWEVENT_SIZE_CHANGED:
                            windowWidthPx = event.window.data1;
                            windowHeightPx = event.window.data2;
                            break;
                        default:
                            break;
                    }
                }
                if (event.type == SDL_MOUSEWHEEL) {
                    scroll=event.wheel.y;
                }
                if (event.type == SDL_MOUSEMOTION) {
                    SDL_GetMouseState( &mouseXPx, &mouseYPx );

                    mouseXWorld = ((mouseXPx+screenMinX)/scale);
                    mouseYWorld = ((mouseYPx+screenMinY)/scale);
                    updateLongitudeLatitude=true;
                }
                if (event.type == SDL_MOUSEBUTTONDOWN) {
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        leftMouseDown=true;
                    }
                    else if (event.button.button == SDL_BUTTON_RIGHT) {
                        rightMouseDown=true;
                    }
                }
                if (event.type == SDL_MOUSEBUTTONUP) {
                    if (event.button.button == SDL_BUTTON_LEFT) {
                        leftMouseDown=false;
                    }
                    else if (event.button.button == SDL_BUTTON_RIGHT) {
                        rightMouseDown=false;
                    }
                }
                if (event.type == SDL_KEYDOWN) {
                    if (event.key.keysym.sym == SDLK_LEFT) {
                        leftPressed=true;
                    }
                    if (event.key.keysym.sym == SDLK_RIGHT) {
                        rightPressed=true;
                    }
                    if (event.key.keysym.sym == SDLK_UP) {
                        upPressed=true;
                    }
                    if (event.key.keysym.sym == SDLK_DOWN) {
                        downPressed=true;
                    }
                    if (event.key.keysym.sym == SDLK_z) {
                        zoomInPressed=true;
                    }
                    if (event.key.keysym.sym == SDLK_x) {
                        zoomOutPressed=true;
                    }
                    if (event.key.keysym.sym == SDLK_s) {
                        sPressed=true;
                    }
                    if (event.key.keysym.sym == SDLK_v) {
                        vPressed=true;
                    }
                    if (event.key.keysym.sym == SDLK_RETURN) {
                        enterPressed=true;
                    }
                    if (event.key.keysym.sym == SDLK_ESCAPE) {
                        escapePressed=true;
                    }
                }
                if (event.type == SDL_KEYUP) {
                    if (event.key.keysym.sym == SDLK_LEFT) {
                        leftPressed=false;
                    }
                    if (event.key.keysym.sym == SDLK_RIGHT) {
                        rightPressed=false;
                    }
                    if (event.key.keysym.sym == SDLK_UP) {
                        upPressed=false;
                    }
                    if (event.key.keysym.sym == SDLK_DOWN) {
                        downPressed=false;
                    }
                    if (event.key.keysym.sym == SDLK_z) {
                        zoomInPressed=false;
                    }
                    if (event.key.keysym.sym == SDLK_x) {
                        zoomOutPressed=false;
                    }
                    if (event.key.keysym.sym == SDLK_s) {
                        sPressed=false;
                    }
                    if (event.key.keysym.sym == SDLK_v) {
                        vPressed=false;
                    }
                    if (event.key.keysym.sym == SDLK_RETURN) {
                        enterPressed=false;
                    }
                    if (event.key.keysym.sym == SDLK_ESCAPE) {
                        escapePressed=false;
                    }
                }
                if (isTyping && event.type == SDL_TEXTINPUT) {
                    typingInput+=event.text.text;
                    if (selectedCity>=0 && selectedCity<cities.size()) {
                        switch (currentTypingTarget) {
                            case BASE_NAME:
                                cities[selectedCity].setName(typingInput);
                                selectedCityNameComponent->setText(typingInput+" ("+std::to_string(selectedCity)+")",renderer,font);
                                break;
                            case PROVINCE_NAME:
                                cities[selectedCity].setProvinceName(typingInput);
                                selectedCityProvinceNameComponent->setText(typingInput,renderer,font);
                                break;
                        }
                    }
                }
            }
            SDL_Keymod modState = SDL_GetModState();
            if (modState & KMOD_SHIFT)
                shiftPressed=true;
            else
                shiftPressed=false;

            if (modState & KMOD_CTRL)
                ctrlPressed=true;
            else
                ctrlPressed=false;


            if (ctrlPressed && vPressed && !prevVPressed && isTyping) {
                char* clipboardText = SDL_GetClipboardText();

                std::string clipboardString(clipboardText);
                typingInput+=clipboardString;
                if (selectedCity>=0 && selectedCity<cities.size()) {
                    switch (currentTypingTarget) {
                        case BASE_NAME:
                            cities[selectedCity].setName(typingInput);
                            selectedCityNameComponent->setText(typingInput+" ("+std::to_string(selectedCity)+")",renderer,font);
                            break;
                        case PROVINCE_NAME:
                            cities[selectedCity].setProvinceName(typingInput);
                            selectedCityProvinceNameComponent->setText(typingInput,renderer,font);
                            break;
                    }
                }
                if (clipboardText) {
                    SDL_free(clipboardText);
                }
            }


            if (leftPressed && !isTyping) {
                screenMinX-=(millis-pmillis);
                mouseXWorld = ((mouseXPx+screenMinX)/scale);
                mouseYWorld = ((mouseYPx+screenMinY)/scale);
                updateLongitudeLatitude=true;
            }
            if (rightPressed && !isTyping) {
                screenMinX+=(millis-pmillis);
                mouseXWorld = ((mouseXPx+screenMinX)/scale);
                mouseYWorld = ((mouseYPx+screenMinY)/scale);
                updateLongitudeLatitude=true;
            }
            if (upPressed && !isTyping) {
                screenMinY-=(millis-pmillis);
                mouseXWorld = ((mouseXPx+screenMinX)/scale);
                mouseYWorld = ((mouseYPx+screenMinY)/scale);
                updateLongitudeLatitude=true;
            }
            if (downPressed && !isTyping) {
                screenMinY+=(millis-pmillis);
                mouseXWorld = ((mouseXPx+screenMinX)/scale);
                mouseYWorld = ((mouseYPx+screenMinY)/scale);
                updateLongitudeLatitude=true;
            }
            if (zoomInPressed && !isTyping) {
                scaleExponent+=(millis-pmillis)*0.001;
                scaleExponent=scaleExponent>maxScaleExponent?maxScaleExponent:scaleExponent;

                //The following relation exists:
                //xScreen = xWorld*scale-screenMinX;
                //And we want the centre of the screen to stay fixed, i.e. xWorld should be unchanged for
                //windowWidthPx/2= xWorld*scale-screenMinX;
                //So
                double centreXWorld = ((windowWidthPx/2.0+screenMinX)/scale);
                //And
                double centreYWorld = ((windowHeightPx/2.0+screenMinY)/scale);
                scale = std::pow(2.0,scaleExponent);

                //Now we still want
                //windowWidthPx/2= xWorld*scale-screenMinX;
                //So
                screenMinX= centreXWorld*scale-windowWidthPx/2.0;
                screenMinY= centreYWorld*scale-windowHeightPx/2.0;
                mouseXWorld = ((mouseXPx+screenMinX)/scale);
                mouseYWorld = ((mouseYPx+screenMinY)/scale);
                updateLongitudeLatitude=true;
            }
            if (zoomOutPressed && !isTyping) {
                scaleExponent-=(millis-pmillis)*0.001;
                scaleExponent=scaleExponent<minScaleExponent?minScaleExponent:scaleExponent;
                //The following relation exists:
                //xScreen = xWorld*scale-screenMinX;
                //And we want the centre of the screen to stay fixed, i.e. xWorld should be unchanged for
                //windowWidthPx/2= xWorld*scale-screenMinX;
                //So
                double centreXWorld = ((windowWidthPx/2.0+screenMinX)/scale);
                //And
                double centreYWorld = ((windowHeightPx/2.0+screenMinY)/scale);
                scale = std::pow(2.0,scaleExponent);
                //Now we still want
                //windowWidthPx/2= xWorld*scale-screenMinX;
                //So
                screenMinX= centreXWorld*scale-windowWidthPx/2.0;
                screenMinY= centreYWorld*scale-windowHeightPx/2.0;
                mouseXWorld = ((mouseXPx+screenMinX)/scale);
                mouseYWorld = ((mouseYPx+screenMinY)/scale);
                updateLongitudeLatitude=true;
            }

            if (updateLongitudeLatitude) {

                double facX = mouseXWorld / mapWidth;
                double facY = mouseYWorld / mapHeight;
                double longitude = long0*(1-facX) + long1*facX;
                double latitude = lat0*(1-facY) + lat1*facY;

                longitudeFormatted = toDMS(longitude,false);
                latitudeFormatted = toDMS(latitude,true);

                longitudeLatitudeString =
                std::to_string(latitudeFormatted.degrees)+"° "+std::to_string(latitudeFormatted.minutes)+"' "+std::to_string(static_cast<int> (latitudeFormatted.seconds))+"'' "+latitudeFormatted.direction+" "+
                std::to_string(longitudeFormatted.degrees)+"° "+std::to_string(longitudeFormatted.minutes)+"' "+std::to_string(static_cast<int> (longitudeFormatted.seconds))+"'' "+longitudeFormatted.direction;

                longitudeLatitudeText=texwrap(longitudeLatitudeString,renderer,font);
            }

            //Save cities
            if (ctrlPressed && sPressed && !prevSPressed && !isTyping) {
                std::cout<<"Saving"<<std::endl;
                jsonClient exporter("cities.json");
                exporter.save(cities,countries);
            }

            //Add cities or neighbours
            if (currentMode==ADDBASE) {
                if (leftMouseDown && !prevLeftMouseDown && shiftPressed) {
                    if (watermap.getValue(mouseXWorld,mouseYWorld) < 128)
                        cities.emplace_back(selectedCountry,cities.size(),"City "+std::to_string(cities.size()),"Province "+std::to_string(cities.size()),mouseXWorld,mouseYWorld);
                }
                else if (rightMouseDown && !prevRightMouseDown) {
                    for (int i = 0; i < cities.size(); ++i) {
                        const auto& city = cities[i];
                        if (city.isSelected(coreTexture,mouseXPx,mouseYPx,screenMinX, screenMinY, scale)) {
                            currentMode=EDITBASE;
                            selectedCity=i;
                            //Update displayed stats


                            selectedCityNameComponent->setText(city.getName()+" ("+std::to_string(city.getId())+")",renderer,font);
                            selectedCityProvinceNameComponent->setText(city.getProvinceName(),renderer,font);


                            selectedCityProvinceIncomeEurosComponent->setText(std::to_string(city.getIncome()),renderer,font);
                            selectedCityOwnerFlagComponent->setTexture(countries[city.getOwner()].getFlag());
                            selectedCityCoreFlagComponent->setTexture(countries[city.getCore()].getFlag());
                            selectedCityOwnerNameComponent->setText(countries[city.getOwner()].getName(),renderer,font);
                            selectedCityCoreNameComponent->setText(countries[city.getCore()].getName(),renderer,font);

                            break;
                        }
                    }
                }
            }
            else if (currentMode==EDITBASE) {
                //Fail-safe, unselect if selected city is out of range
                if (selectedCity<0 || selectedCity>=cities.size()) {
                    //Either way, deselect
                    currentMode=ADDBASE;
                    selectedCity=-1;
                }
                //Shift + right-click existing city to add neighbour
                else if (rightMouseDown && !prevRightMouseDown && shiftPressed) {

                    for (int i = 0; i < cities.size(); ++i) {
                        auto& city = cities[i];
                        if (city.isSelected(coreTexture,mouseXPx,mouseYPx,screenMinX, screenMinY, scale)) {
                            if (i!=selectedCity) {
                                city.addNeighbour(selectedCity);
                                cities[selectedCity].addNeighbour(i);
                                break;
                            }
                        }
                    }



                    //Either way, deselect
                    currentMode=ADDBASE;
                    selectedCity=-1;
                }
                //Click anywhere outside the editor window to cancel
                else if ( ((leftMouseDown && !prevLeftMouseDown) || (rightMouseDown && !prevRightMouseDown) ) && !editCityContainer.getIsMouseOver() ) {
                    currentMode=ADDBASE;
                    selectedCity=-1;
                }

            }

            if (isTyping) {

                //Hit escape, enter, or click to quit typing
                if (leftMouseDown && !prevLeftMouseDown)
                    isTyping= false;
                if (rightMouseDown && !prevRightMouseDown)
                    isTyping= false;
                if (enterPressed && !prevEnterPressed) {
                    isTyping= false;
                }
                if (escapePressed && !prevEscapePressed) {
                    isTyping= false;
                }
            }





            //Update which tiles are ready
            for (tile& tile : tiles) {
                tile.update(screenMinX,screenMinX+windowWidthPx,screenMinY,screenMinY+windowHeightPx,scale,renderer);
            }

            //Update the containers, and react to ui button presses
            if (currentMode==ADDBASE) {
                nothingSelectedContainer.update(mouseXPx,mouseYPx,windowWidthPx,windowHeightPx,leftMouseDown && !prevLeftMouseDown,rightMouseDown && !prevRightMouseDown);
                if (decrementCountryButtonComponent->getIsClicked()) {
                    if (selectedCountry==0)
                        selectedCountry=countries.size()-1;
                    else
                        selectedCountry--;
                    selectedCountryFlagComponent->setTexture(countries[selectedCountry].getFlag());
                    selectedCountryNameComponent->setText(countries[selectedCountry].getName(),renderer,font);
                }
                if (incrementCountryButtonComponent->getIsClicked()) {
                    selectedCountry=(selectedCountry+1) % countries.size();
                    selectedCountryFlagComponent->setTexture(countries[selectedCountry].getFlag());
                    selectedCountryNameComponent->setText(countries[selectedCountry].getName(),renderer,font);
                }
            }
            else if (currentMode==EDITBASE) {
                editCityContainer.update(mouseXPx,mouseYPx,windowWidthPx,windowHeightPx,leftMouseDown && !prevLeftMouseDown,rightMouseDown && !prevRightMouseDown);
                if (selectedCity>=0 && selectedCity<cities.size()) {
                    if (selectedCityNameEditButtonComponent->getIsClicked()) {
                        currentTypingTarget=BASE_NAME;
                        isTyping=true;
                        typingInput="";
                        cities[selectedCity].setName(typingInput);
                        selectedCityNameComponent->setText(typingInput+" ("+std::to_string(selectedCity)+")",renderer,font);
                    }
                    else if (selectedCityProvinceNameEditButtonComponent->getIsClicked()) {
                        currentTypingTarget=PROVINCE_NAME;
                        isTyping=true;
                        typingInput="";
                        cities[selectedCity].setProvinceName(typingInput);
                        selectedCityProvinceNameComponent->setText(typingInput,renderer,font);
                    }
                    else if (selectedCityDecrementOwnerButtonComponent->getIsClicked()) {
                        if (cities[selectedCity].getOwner()==0)
                            cities[selectedCity].setOwner(countries.size()-1);
                        else
                            cities[selectedCity].setOwner(cities[selectedCity].getOwner()-1);
                        selectedCityOwnerFlagComponent->setTexture(countries[cities[selectedCity].getOwner()].getFlag());
                        selectedCityOwnerNameComponent->setText(countries[cities[selectedCity].getOwner()].getName(),renderer,font);
                    }
                    else if (selectedCityIncrementOwnerButtonComponent->getIsClicked()) {
                        cities[selectedCity].setOwner((cities[selectedCity].getOwner()+1)%countries.size());
                        selectedCityOwnerFlagComponent->setTexture(countries[cities[selectedCity].getOwner()].getFlag());
                        selectedCityOwnerNameComponent->setText(countries[cities[selectedCity].getOwner()].getName(),renderer,font);
                    }
                    else if (selectedCityDecrementCoreButtonComponent->getIsClicked()) {
                        if (cities[selectedCity].getCore()==0)
                            cities[selectedCity].setCore(countries.size()-1);
                        else
                            cities[selectedCity].setCore(cities[selectedCity].getCore()-1);
                        selectedCityCoreFlagComponent->setTexture(countries[cities[selectedCity].getCore()].getFlag());
                        selectedCityCoreNameComponent->setText(countries[cities[selectedCity].getCore()].getName(),renderer,font);
                    }
                    else if (selectedCityIncrementCoreButtonComponent->getIsClicked()) {
                        cities[selectedCity].setCore((cities[selectedCity].getCore()+1)%countries.size());
                        selectedCityCoreFlagComponent->setTexture(countries[cities[selectedCity].getCore()].getFlag());
                        selectedCityCoreNameComponent->setText(countries[cities[selectedCity].getCore()].getName(),renderer,font);
                    }
                }
            }


            SDL_SetRenderDrawColor(renderer, 0x00, 0x00, 0x00, 0x00);
            SDL_RenderClear( renderer );

            for (const tile& tile : tiles) {
                tile.draw(screenMinX,screenMinY,scale,renderer);
            }

            for (const city& city : cities) {
                city.display(cityTexture,coreTexture,cities,countries,screenMinX,screenMinY,windowWidthPx,windowHeightPx,scale,renderer);
            }


            if (currentMode==ADDBASE) {
                nothingSelectedContainer.display(renderer,windowWidthPx,windowHeightPx);
            }
            else if (currentMode==EDITBASE) {
                editCityContainer.display(renderer,windowWidthPx,windowHeightPx);
            }


            longitudeLatitudeText.render(0,0,renderer);

            SDL_RenderPresent( renderer );

            pmillis=millis;

            prevLeftMouseDown=leftMouseDown;
            prevRightMouseDown=rightMouseDown;
            prevEnterPressed=enterPressed;
            prevEscapePressed=escapePressed;
            prevSPressed=sPressed;
            prevVPressed=vPressed;
        }

        std::cout<<"Freeing tiles"<<std::endl;
        //We need the tile destructor (unloads loaded textures) to be called before we delete the renderer
        tiles.clear();
        std::cout<<"Freeing countries"<<std::endl;
        countries.clear();

        std::cout<<"Clearing textures"<<std::endl;
        ballInWater.clear();
        cityTexture.clear();
        coreTexture.clear();
        uiBackground.clear();
        uiLeftButtonTexture.clear();
        uiRightButtonTexture.clear();
        processedAssetsText.clear();
        euroTexture .clear();
        longitudeLatitudeText.clear();
    }//Ending the scope makes all textures unloaded... I already just unloaded them, but you can never be too safe
    //Delete everything
    {
        std::cout<<"Freeing renderer"<<std::endl;
        SDL_DestroyRenderer(renderer);
        std::cout<<"Destroying window"<<std::endl;
        SDL_DestroyWindow(window);
        TTF_CloseFont(font);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
    }
    return 0;
}

//Process finished with exit code -1073741819 (0xC0000005
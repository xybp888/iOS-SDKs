
//
//  CPChargingStationConnection.h
//  CarPlay
//
//  Copyright © 2024 Apple Inc. All rights reserved.
//

#import <Foundation/Foundation.h>

NS_ASSUME_NONNULL_BEGIN

/// Constants for the connector types available at charging stations.
typedef NS_ENUM(NSInteger, CPChargingStationConnectionConnector) {
    /**
     A combined charging system 1 (CCS1) connector.

     This type of connector combines slow AC charging and fast DC charging into a connector and is common in North America and South Korea.
     */
    CPChargingStationConnectionConnectorCCS1     NS_SWIFT_NAME(ccs1),
    
    /**
     A combined charging system 2 (CCS2) connector.

     This type of connector combines slow AC charging and fast DC charging into a single connector and is common in
     Europe, Australia, the Asia-Pacific region, and the Middle East.
     */
    CPChargingStationConnectionConnectorCCS2     NS_SWIFT_NAME(ccs2),
    
    /**
     A J1772 connector with alternating current.

     This connector supports AC charging at 120V and 240V and is common in North America and Japan.
     */
    CPChargingStationConnectionConnectorJ1772    NS_SWIFT_NAME(j1772),
    
    /**
     A CHAdeMO connector with direct current.

     The “CHAarge de MOve” connector supports DC charging and is common in Japan. Some older vehicles in North America
     and Europe also support this connector type.
     */
    CPChargingStationConnectionConnectorCHAdeMO  NS_SWIFT_NAME(chaDeMo),
    
    /**
     A Mennekes connector.

     This type of connector supports AC charging. It’s standard in Europe and commonly available in Australia, New Zealand,
     parts of Asia, South America, and Africa.
     */
    CPChargingStationConnectionConnectorMennekes NS_SWIFT_NAME(mennekes),
    
    /**
     A GB/T connector with direct current.

     This connector type offers DC charging for electric vehicles in China.
     */
    CPChargingStationConnectionConnectorGBTDC    NS_SWIFT_NAME(gbtDC),
    
    /**
     A GB/T connector with alternating current.

     This connector type offers AC charging for electric vehicles in China.
     */
    CPChargingStationConnectionConnectorGBTAC    NS_SWIFT_NAME(gbtAC),
    
    /**
     A NACS connector with direct current.

     The North American charging standard (NACS) connector supports both AC and DC charging in a single unified plug.
     This type of connector is commonly available in North America.
     */
    CPChargingStationConnectionConnectorNACSDC   NS_SWIFT_NAME(nacsDC),
    
    /**
     A NACS connector with alternating current.

     The North American charging standard (NACS) connector supports both AC and DC charging in a single unified plug.
     This type of connector is commonly available in North America. 
     */
    CPChargingStationConnectionConnectorNACSAC   NS_SWIFT_NAME(nacsAC),
} NS_SWIFT_NAME(CPChargingStationConnection.Connector);

/**
 Details about the equipment at an electric vehicle charging station.

 A `CPChargingStationConnection` object stores information an electric vehicle owner needs to know about a nearby charging station.
 This type specifies the kind of charging connector the station supports and the available voltage and power levels. Navigation apps
 display this information in a scrolling panel on top of their map content.

 Instantiate this type and specify it with the rest of the panel content when initializing your ``CPMapPanel`` object. This type doesn’t support
 direct interactions, but you can add buttons to your map panel to perform any required actions. If the charging station supports multiple
 charging configurations, you can create multiple instances of this type for display in your map panel.

 > Note: When displaying charging station connection details, also display configurations the current vehicle supports, if known.
 */
API_AVAILABLE(ios(27.0)) API_UNAVAILABLE(tvos) API_UNAVAILABLE(macos, watchos)
@interface CPChargingStationConnection : NSObject <NSCopying, NSSecureCoding>

/**
 Creates a charging station connection object with information about a specific charging configuration.

 - Parameters:
     - connector: The type of connector available at the charging station.
     - voltage: The voltage the connector supplies to the vehicle.
     - power: The amount of power the plug delivers to the vehicle.
 - Returns: An initialized charging station connection object.

 Create one or more `CPChargingStationConnection` objects to represent the primary configurations available at the charging station.
 */
- (instancetype)initWithConnector:(CPChargingStationConnectionConnector)connector
                          voltage:(NSMeasurement<NSUnitElectricPotentialDifference *> *)voltage
                            power:(NSMeasurement<NSUnitPower *> *)power;

/// The type of connector the station provides for vehicles.
@property (nonatomic, assign, readonly) CPChargingStationConnectionConnector connector;

/**
 The supported voltage level at the charging station.

 Voltage levels determine whether the station supports fast charging of vehicles. For example, a station that supports 240 volts
 or higher allows someone to charge their vehicle more quickly.
 */
@property (nonatomic, strong, readonly) NSMeasurement<NSUnitElectricPotentialDifference *> *voltage;

/// The supported power level at the charging station.
@property (nonatomic, strong, readonly) NSMeasurement<NSUnitPower *> *power;

@end

NS_ASSUME_NONNULL_END

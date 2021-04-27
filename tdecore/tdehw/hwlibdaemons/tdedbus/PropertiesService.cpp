/*
 * PropertiesService.cpp
 *
 *  Created on: Feb 7, 2021
 *      Author: emanoil
 *
 * hardwarecontrol Copyright (C) 2009 hardwarecontrol development team
 *
 * This program is free software; you can redistribute it and/or modify
 * it under the terms of the GNU General Public License version 2
 * as published by the Free Software Foundation.
 *
 * This program is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this program; if not, write to the Free Software
 * Foundation, Inc., 59 Temple Place, Suite 330, Boston, MA 02111-1307 USA
 */
#include "PropertiesService.h"

PropertiesService::PropertiesService(TQT_DBusConnection &conn)
: m_connection(&conn)
{
    // TODO Auto-generated constructor stub

}

PropertiesService::~PropertiesService()
{
    // TODO Auto-generated destructor stub
}

bool PropertiesService::handleSignalSend(const TQT_DBusMessage& reply) {

    return true;
}
TQString PropertiesService::objectPath() const {

    return TQString();
}

bool PropertiesService::Get(const TQString& interface, const TQString& name, TQT_DBusVariant& value, TQT_DBusError& error) {

    return true;
}

bool PropertiesService::Set(const TQString& interface, const TQString& name, const TQT_DBusVariant& value, TQT_DBusError& error) {

    return true;
}

bool PropertiesService::GetAll(const TQString& interface, TQMap< TQString, TQT_DBusVariant >& properties, TQT_DBusError& error) {

    properties = TQMap< TQString, TQT_DBusVariant >();
    return true;
}

void PropertiesService::handleMethodReply(const TQT_DBusMessage& reply){
    m_connection->send(reply);
}

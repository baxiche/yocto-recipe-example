#include <iostream>

#include <boost/asio/io_context.hpp>
#include <boost/container/flat_map.hpp>

#include <sdbusplus/asio/connection.hpp>
#include <sdbusplus/asio/object_server.hpp>

boost::asio::io_context io;

int main()
{
	auto systemBus = std::make_shared<sdbusplus::asio::connection>(io);
	sdbusplus::asio::object_server objServer(systemBus);
	systemBus->request_name("monitor.interface");

	auto iface = objServer.add_interface("/monitor/service", "monitor.say.hello");
	iface->register_method("hello", [](){ std::cout << "hello world" << std::endl; });
	iface->initialize();

	auto ifam = std::make_unique<sdbusplus::bus::match_t>(
			static_cast<sdbusplus::bus_t&>(*systemBus),
			sdbusplus::bus::match::rules::interfacesAdded("/path/to/obj"),
			//sdbusplus::bus::match::rules::interfacesAdded(),
			[](sdbusplus::message_t& msg){
			  using DBusValueVariant =
						 std::variant<std::string, int64_t, uint64_t, double, int32_t, uint32_t,
                    int16_t, uint16_t, uint8_t, bool, std::vector<uint8_t>>;
				using DBusInterface = boost::container::flat_map<std::string, DBusValueVariant>;
				using DBusObject = boost::container::flat_map<std::string, DBusInterface>;

				sdbusplus::message::object_path path;
				DBusObject interfaces;
				msg.read(path, interfaces);
				std::cout << "get interface added in path: " << path.str << '\n';
                for (auto i : interfaces){
                    std::cout <<   "dbus object new interfaces: " << i.first << '\n';
                    for (auto j : i.second){
                      std::cout << "dbus interfaces new property: " << j.first << '\n';
                    }
                }

			});


	io.run();
	return 0;
}

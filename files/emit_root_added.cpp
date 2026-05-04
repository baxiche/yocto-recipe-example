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
	systemBus->request_name("emit.root.added");

	auto iface = objServer.add_interface("/path/to/obj", "create.new.interface");
	iface->register_method("gogo", [&](){ 
            auto ii = objServer.add_interface("/path/to/obj/new", "new.interface");
			ii->register_property("secretProperty", 42);
			ii->initialize();
			std::cout << "create new interface: /path/to/new/obj new.interface" << std::endl;
	});
	iface->initialize();

	io.run();
	return 0;
}

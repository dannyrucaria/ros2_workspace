import rclpy
from rclpy.node import Node
from py_tuto_interfaces_akmal.srv import HotelService

class HotelServiceServer(Node):
    def __init__(self):
        super().__init__('hotel_service_server')
        self.srv = self.create_service(HotelService, 'hotel_service', self.handle_request)

    def handle_request(self, request, response):
        if request.main_option == 0:
            response.response = (
                "Welcome to the hotel service!\n"
                "1 - Food\n"
                "2 - Drinks\n"
                "3 - Customer Service"
            )
        elif request.main_option == 1 and request.sub_option == 0:
            response.response = (
                "Food Menu:\n"
                "1 - Fish & Chips\n"
                "2 - Chicken Chop\n"
                "3 - Fried Noodles\n"
                "4 - Grilled Steak\n"
                "5 - Caesar Salad"
            )
        elif request.main_option == 1:
            menu = {
                1: "Fish & Chips",
                2: "Chicken Chop",
                3: "Fried Noodles",
                4: "Grilled Steak",
                5: "Caesar Salad"
            }
            if request.sub_option in menu:
                response.response = f"Good choice, our chef will prepare your {menu[request.sub_option]} in 15 minutes, please wait."
            else:
                response.response = "Sorry, we do not have the meal you requested."
        elif request.main_option == 2 and request.sub_option == 0:
            response.response = (
                "Drink Menu:\n"
                "1 - British Tea\n"
                "2 - Black Coffee\n"
                "3 - Latte\n"
                "4 - Sprite\n"
                "5 - Coca Cola"
            )
        elif request.main_option == 2:
            drinks = {
                1: "British Tea",
                2: "Black Coffee",
                3: "Latte",
                4: "Sprite",
                5: "Coca Cola"
            }
            if request.sub_option in drinks:
                response.response = f"Good choice, your {drinks[request.sub_option]} will arrive in your room in 10 minutes."
            else:
                response.response = "Sorry, we do not have the drink you requested."
        elif request.main_option == 3:
            response.response = "Customer Service: Please hold while we connect you with the front desk."
        else:
            response.response = "Invalid option. Please try again."
        return response


def main(args=None):
    rclpy.init(args=args)
    node = HotelServiceServer()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == '__main__':
    main()

